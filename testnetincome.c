/* Windows tests for netincome.c(KES 50000(gross salary) 1(month) = KES 39029.15)
 groups tests by:
 1.timing 2.size 3.viewpoint 4.non-functional quality.
 Skips optional service/UI checks if unavailable.
 * Build & run (cmd.exe): gcc -o test_netincome test_netincome.c -lm && test_netincome */
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

 // Windows names for the functions that popen/pclose have on Mac and Linux 
#define popen  _popen
#define pclose _pclose

// Renames netincome.c's main so internal functions can be unit-tested without duplicate main() 
#define main netincome_main
#include "netincome.c"
#undef main

//HELPERS
static int passed = 0, failed = 0, skipped = 0;

/* Section and test-type banners */
static void family(const char* title) {
    printf("\n==================== %s ====================\n", title);
}
static void heading(const char* name, const char* question) {
    printf("\n-- %s: %s\n", name, question);
}

/* Result counters and status printers */
static void report(const char* type, const char* name, int ok, const char* detail) {
    if (ok) {
        printf("PASS [%s] %s\n", type, name);
        passed++;
    }
    else {
        printf("FAIL [%s] %s -> %s\n", type, name, detail);
        failed++;
    }
}

static void skip(const char* type, const char* name, const char* why) {
    printf("SKIP [%s] %s (%s)\n", type, name, why);
    skipped++;
}

/* check: is this true? */
static void check(const char* type, const char* name, int ok) {
    report(type, name, ok, "the condition is false");
}

/* check_code: two exit codes must be equal */
static void check_code(const char* type, const char* name, int got, int expected) {
    char detail[100];
    snprintf(detail, sizeof detail, "exit code %d, expected %d", got, expected);
    report(type, name, got == expected, detail);
}

/* check_text: two texts must be exactly equal */
static void check_text(const char* type, const char* name, const char* got, const char* expected) {
    char detail[700];
    snprintf(detail, sizeof detail, "got '%s', expected '%s'", got, expected);
    for (char* c = detail; *c; c++) {   /* show a new line as a space, so the message fits on one line */
        if (*c == '\n') *c = ' ';
    }
    report(type, name, strcmp(got, expected) == 0, detail);
}

/*Tolerance check for floating-point currency values*/
static void check_money(const char* type, const char* name, double got, double expected) {
    char detail[100];
    snprintf(detail, sizeof detail, "got %.2f, expected %.2f", got, expected);
    report(type, name, fabs(got - expected) < 0.005, detail);
}

/* Windows command, CLI, HTTP, clock, and file helpers */
static int run(const char* command, char* out, size_t size) {
    char full[2300];
    snprintf(full, sizeof full, "%s 2>&1", command);   /* 2>&1 = also catch the error messages */
    FILE* p = popen(full, "r");
    size_t n = p ? fread(out, 1, size - 1, p) : 0;
    out[n] = '\0';
    return p ? pclose(p) : -1;    /* on Windows pclose already returns the exit code */
}

/* netincome: runs the compiled program*/
static int netincome(const char* args, char* out, size_t size) {
    char command[2200];
    snprintf(command, sizeof command, "netincome_test.exe %s", args);
    return run(command, out, size);
}

/* run_with_input: runs the program and "types" the given text into it, like a person at the keyboard */
static int run_with_input(const char* text, char* out, size_t size) {
    FILE* f = fopen("netincome_input.txt", "w");   /* make a small file holding the typed answers */
    if (f == NULL) {
        out[0] = '\0';
        return -1;
    }
    fputs(text, f);
    fclose(f);
    int code = run("netincome_test.exe < netincome_input.txt", out, size);   /* feed the file to the program */
    remove("netincome_input.txt");                                            /* delete the file again */
    return code;
}

static int website(const char* path, int with_headers, char* out, size_t size) {
    char command[300];
    snprintf(command, sizeof command, "curl -s -m 30 %s \"http://localhost:8000%s\"",
        with_headers ? "-i" : "", path);
    return run(command, out, size);
}

static double now(void) {
    return (double)clock() / CLOCKS_PER_SEC;
}

static int file_exists(const char* name) {
    FILE* f = fopen(name, "r");
    if (f) fclose(f);
    return f != NULL;
}

// 1. SIZE: how much is tested at once?


/* Unit tests for input parsers, deductions, PAYE, and rounding */
static void test_unit(void) {
    heading("UNIT", "Does ONE small function work on its own?");
    const char* type = "unit";
    double salary;
    int months;

    check(type, "parse_double reads '50000' as the number 50000", parse_double("50000", &salary) == 1 && salary == 50000);
    check(type, "parse_double refuses 'abc', it is not a number", parse_double("abc", &salary) == 0);
    check(type, "parse_double refuses 'inf', it is not a real amount", parse_double("inf", &salary) == 0);
    check(type, "parse_months reads '12' as the number 12", parse_months("12", &months) == 1 && months == 12);
    check(type, "parse_months refuses '0', at least 1 month is needed", parse_months("0", &months) == 0);
    check(type, "parse_months refuses '1.5', months must be whole", parse_months("1.5", &months) == 0);


    check_money(type, "NSSF of 50000 is 6% = 3000", nssf(50000), 3000.00);
    check_money(type, "NSSF stops growing at the limit: 200000 gives 6480, not 12000", nssf(200000), 6480.00);
    check_money(type, "SHIF of 50000 is 2.75% = 1375", shif(50000), 1375.00);
    check_money(type, "SHIF has a minimum: 5000 gives 300, not 137.50", shif(5000), 300.00);
    check_money(type, "SHIF of a salary of 0 is 0 (the minimum does not apply)", shif(0), 0.00);
    check_money(type, "Housing Levy of 50000 is 1.5% = 750", housing_levy(50000), 750.00);

    check_money(type, "PAYE on a taxable income of 44875 is 5845.85", monthly_paye(44875), 5845.85);
    check_money(type, "PAYE on a low income (20000) is 0", monthly_paye(20000), 0.00);
    check_money(type, "round_to_cents rounds 10.126 to 10.13", round_to_cents(10.126), 10.13);
}

/* Integration test comparing Docker image output against native CLI output */
static void test_integration(void) {
    heading("INTEGRATION", "Do TWO pieces work together? (the Docker image + the program)");
    const char* type = "integration";
    const char* name = "the container prints the same as the program for 50000 for 1 month";
    char out[300], native[300], container[300];
    if (run("docker image inspect netincome:1.0 > nul", out, sizeof out) != 0) {
        skip(type, name, "image netincome:1.0 not found: run docker build -t netincome:1.0 .");
        return;
    }
    netincome("50000 1", native, sizeof native);
    run("docker run --rm netincome:1.0 50000 1", container, sizeof container);
    check_text(type, name, container, native);
}

/* System test against requirements R1/R2 via the running web endpoint */
static void test_system(void) {
    heading("SYSTEM", "Does the WHOLE application meet the written requirements?");
    const char* type = "system";
    char out[400];
    if (website("/calculate?salary=50000&months=1", 0, out, sizeof out) != 0) {
        skip(type, "R1 and R2", "needs curl and the website: python3 server.py");
        return;
    }
    check(type, "R1: the user can calculate 50000 for 1 month and gets 39029.15",
        strstr(out, "Total net income : KES 39029.15") != NULL);
    website("/calculate?salary=abc&months=1", 0, out, sizeof out);
    check(type, "R2: bad input ('abc') gives a clear error", strstr(out, "must be a valid number") != NULL);
}

/* End-to-end browser test placeholder (manual step, skipped in C runner) */
static void test_end_to_end(void) {
    heading("END TO END", "Can a PERSON do the whole task, from the first click to the answer?");
    skip("end-to-end", "open the page, press Calculate with 50000 and 12, read KES 468349.80",
        "manual: start python3 server.py and open http://localhost:8000 in a browser");
}


// 2. TIMING

/* Smoke test: clean build and basic execution */
static void test_smoke(int build_code, const char* build_output) {
    heading("SMOKE", "Does it even start? (broad and shallow: run this FIRST)");
    const char* type = "smoke";
    char out[300];
    /* -Wall asks the compiler to warn about suspicious code. No output = no warnings. */
    check(type, "netincome.c compiles without warnings", build_code == 0 && build_output[0] == '\0');
    check_code(type, "the program starts and exits with 0 for 50000 for 1 month",
        netincome("50000 1", out, sizeof out), 0);
}

/* Sanity test: baseline check after a single targeted change */
static void test_sanity(void) {
    heading("SANITY", "Did my ONE change work? (narrow and quick: run it right after the change)");
    const char* type = "sanity";
    char out[300];
    netincome("50000 1", out, sizeof out);
    check_text(type, "after the rate change, 50000 is still 39029.15 and not a different amount",
        out, "Total net income : KES 39029.15\n");
}

/* Regression test table across salaries, months, zero salary, and tax thresholds */
static void test_regression(void) {
    heading("REGRESSION", "Did my change break anything that worked BEFORE? (broad: run after EVERY change)");
    const char* type = "regression";
    char out[300], name[100];

    /* a table: the inputs, and the exact text expected */
    struct { const char* args, * expected; } known[] = {
        { "50000 1",   "Total net income : KES 39029.15\n" },
        { "50000 12",  "Total net income : KES 468349.80\n" },   // 12 months is 12 times one month 
        { "100000 1",  "Total net income : KES 70441.65\n" },    // a higher salary reaches higher tax bands
        { "200000 1",  "Total net income : KES 137130.65\n" },   // NSSF stops at its limit (6480) 
        { "1000000 1", "Total net income : KES 658279.65\n" },   // a very high salary reaches the top band 
        { "0 12",      "Total net income : KES 0.00\n" },        // no salary: nothing to deduct, nothing paid 
        { "20000 1",   "Total net income : KES 17950.00\n" },    // a low salary pays no PAYE tax 
        { "24000 1",   "Total net income : KES 21540.00\n" },
    };
    for (size_t i = 0; i < sizeof known / sizeof known[0]; i++) {
        netincome(known[i].args, out, sizeof out);
        snprintf(name, sizeof name, "%s still gives the right answer", known[i].args);
        check_text(type, name, out, known[i].expected);
    }
}


//   3. VIEWPOINT

/* Acceptance tests for interactive user flow and error messages */
static void test_acceptance(void) {
    heading("ACCEPTANCE", "Does it give the USER what they need? (the user decides, not the developer)");
    const char* type = "acceptance";
    char out[300], negative[300];
    run_with_input("50000\n12\n", out, sizeof out);   /* the employee types 50000, Enter, 12, Enter */
    check(type, "story A: typing 50000 and 12 gives the answer KES 468349.80",
        strstr(out, "Total net income : KES 468349.80") != NULL);

    netincome("abc 2", out, sizeof out);
    netincome("-5000 1", negative, sizeof negative);
    check(type, "story B: a wrong input tells the employee what to fix",
        strstr(out, "must be a valid number") != NULL && strstr(negative, "cannot be negative") != NULL);
}

/* UI tests for CLI prompts and HTML form elements */
static void test_ui(void) {
    heading("UI", "Is what the person SEES and TYPES clear?");
    const char* type = "ui";
    char out[300];
    run_with_input("50000\n", out, sizeof out);   /* give a salary, then stop */
    check(type, "the program asks for 'Enter the monthly salary (KES):' and then 'Enter the number of months:'",
        strstr(out, "Enter the monthly salary (KES):") != NULL && strstr(out, "Enter the number of months:") != NULL);
    check(type, "the web page has a Monthly salary box, a Number of months box and a Calculate button",
        run("findstr /c:\"Monthly salary</label>\" index.html >nul && findstr /c:\"Number of months</label>\" index.html >nul "
            "&& findstr /c:\"Calculate net income</button>\" index.html >nul", out, sizeof out) == 0);
}

/* API contract tests for JSON content type and response payload structure */
static void test_api(void) {
    heading("API", "Does the endpoint keep its CONTRACT? (other programs depend on it)");
    const char* type = "api";
    char out[600];
    if (website("/calculate?salary=50000&months=1", 1, out, sizeof out) != 0) {
        skip(type, "the JSON contract", "needs curl and the website: python3 server.py");
        return;
    }
    check(type, "the reply is JSON (Content-Type: application/json)", strstr(out, "application/json") != NULL);
    check(type, "a good reply is {\"ok\": true, \"output\": \"Total net income : KES 39029.15\"}",
        strstr(out, "{\"ok\": true, \"output\": \"Total net income : KES 39029.15\"}") != NULL);
    website("/calculate?salary=abc&months=1", 0, out, sizeof out);
    check(type, "an error reply has the same shape: {\"ok\": false, \"output\": ...}",
        strstr(out, "{\"ok\": false, \"output\": \"") != NULL);
}

/* Validation table checking allowed inputs, 0 salary, 0 months, bad tokens, arg counts, and exit codes */
static void test_validation(void) {
    heading("VALIDATION", "Are the INPUT RULES enforced? (what is accepted, what is refused)");
    const char* type = "validation";
    char out[300], name[100];
    struct { const char* args; int code; } rules[] = {
        { "50000 1",    0 },    // a salary and a whole number of months: accepted 
        { "0 1",        0 },    // a salary of 0 is odd but allowed: accepted 
        { "50000.50 3", 0 },    // a salary with cents: accepted 
        { "abc 2",      1 },    //text instead of a salary: refused 
        { "50000abc 2", 1 },    // starts like a number but is not one: refused 
        { "50000 abc",  1 },    // text instead of months: refused 
        { "50000 0",    1 },    // zero months: refused 
        { "50000 -3",   1 },    // negative months: refused 
        { "50000 1.5",  1 },    //months must be whole: refused 
        { "inf 1",      1 },    // infinity is not a salary: refused 
        { "nan 1",      1 },    //"not a number" is not a salary: refused 
        { "50000",      1 },    // only one value: refused (the usage message is shown) 
        { "50000 1 2",  1 },    // three values: refused 
        { "-5000 1",    2 },    // a negative salary: refused with its own exit code
    };
    for (size_t i = 0; i < sizeof rules / sizeof rules[0]; i++) {
        if (rules[i].code == 0) {
            snprintf(name, sizeof name, "'%s' is accepted", rules[i].args);
        }
        else {
            snprintf(name, sizeof name, "'%s' is refused with exit code %d", rules[i].args, rules[i].code);
        }
        check_code(type, name, netincome(rules[i].args, out, sizeof out), rules[i].code);
    }
}

// NON-FUNCTIONAL: not WHAT it does, but HOW WELL it does it


/* Security checks for shell-like payloads and non-root container user */
static void test_security(void) {
    heading("SECURITY", "Can it be ABUSED?");
    const char* type = "security";
    char out[300];
    remove("netincome_pwned");
    int code1 = netincome("\"50000 && type nul > netincome_pwned\" 1", out, sizeof out);
    int code2 = netincome("\"50000 | type nul > netincome_pwned\" 1", out, sizeof out);
    check(type, "a command hidden in the input is refused, not run",
        code1 == 1 && code2 == 1 && !file_exists("netincome_pwned"));
    check(type, "the Dockerfile does not run the program as root",
        run("findstr /c:\"USER 65534\" Dockerfile >nul", out, sizeof out) == 0);
}

/* Performance benchmark for 20 repeated CLI runs */
static void test_performance(void) {
    heading("PERFORMANCE", "Is it FAST ENOUGH?");
    const char* type = "performance";
    char out[300], detail[100];
    double start = now();
    for (int i = 0; i < 20; i++) netincome("50000 1", out, sizeof out);
    double seconds = now() - start;
    snprintf(detail, sizeof detail, "20 runs took %.2f seconds", seconds);
    report(type, "20 runs take less than 10 seconds", seconds < 10, detail);
}


int main(void) {
    char build_output[1000];

    /* Build the program we are going to test: netincome.c -> netincome_test.exe */
    int build_code = run("gcc -Wall -o netincome_test.exe netincome.c -lm", build_output, sizeof build_output);

    family("TIMING: when do I run the test?   smoke -> sanity -> regression");
    test_smoke(build_code, build_output);
    if (build_code != 0) {              /* without the program, the other tests cannot run */
        printf("\nThe program does not compile, so the other tests were not run:\n%s", build_output);
    }
    else {
        test_sanity();
        test_regression();

        family("SIZE: how much is tested at once?   unit -> integration -> system -> end to end");
        test_unit();
        test_integration();
        test_system();
        test_end_to_end();

        family("VIEWPOINT: what, or whose need, is checked?   acceptance, UI, API, validation");
        test_acceptance();
        test_ui();
        test_api();
        test_validation();

        family("NON-FUNCTIONAL: HOW WELL does it work?");
        test_security();
        test_performance();
    }

    remove("netincome_test.exe");       /* clean up the files we made */
    remove("netincome_pwned");
    remove("netincome_input.txt");

    printf("\n%d passed, %d failed, %d skipped\n", passed, failed, skipped);
    if (failed == 0) {
        printf("All tests passed\n");
    }
    else {
        printf("Some tests failed\n");
    }


    return failed ? 1 : 0;
}