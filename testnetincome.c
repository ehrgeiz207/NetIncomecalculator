/* test_netincome.c - Compile with: gcc -Wall -Wextra -o test_netincome test_netincome.c -lm && ./test_netincome */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifndef _WIN32
  #include <sys/wait.h>
#endif

/* If netincome.c defines main(), rename it during compilation so this file owns main().
   Adjust the #include path or function names if your functions are in a header/module. */
#define main netincome_main
#include "netincome.c"
#undef main

static int passed = 0;
static int failed = 0;

static void check_cond(const char *name, int ok, const char *reason) {
    if (ok) {
        printf("PASS: %s\n", name);
        passed++;
    } else {
        printf("FAIL: %s -> %s\n", name, reason);
        failed++;
    }
}

static int run_cmd(const char *cmd, char *buf, size_t cap) {
    char wrapped[2048];
    snprintf(wrapped, sizeof wrapped, "%s 2>&1", cmd);
    FILE *fp = popen(wrapped, "r");
    if (!fp) {
        if (cap > 0) buf[0] = '\0';
        return -1;
    }
    size_t n = fread(buf, 1, cap - 1, fp);
    buf[n] = '\0';
    int status = pclose(fp);
    return WIFEXITED(status) ? WEXITSTATUS(status) : -1;
}

static void test_cli_validation_and_negatives(void) {
    char out[512];

    /* Non-numeric inputs */
    int rc_letters = run_cmd("./netincome_bin abc 1", out, sizeof out);
    check_cond("rejects non-numeric first arg", rc_letters != 0, "expected non-zero exit code");

    int rc_mixed = run_cmd("./netincome_bin 50000abc 1", out, sizeof out);
    check_cond("rejects trailing letters in numeric arg", rc_mixed != 0, "expected non-zero exit code");

    /* Negative numbers */
    int rc_neg_salary = run_cmd("./netincome_bin -50000 1", out, sizeof out);
    check_cond("rejects negative salary", rc_neg_salary != 0, "expected non-zero exit code");

    int rc_neg_months = run_cmd("./netincome_bin 50000 -1", out, sizeof out);
    check_cond("rejects negative month count", rc_neg_months != 0, "expected non-zero exit code");
}

int main(void) {
    char build_out[1024];
    int build_rc = run_cmd("cc -Wall -Wextra -o netincome_bin netincome.c -lm", build_out, sizeof build_out);
    check_cond("compiles netincome.c cleanly", build_rc == 0, build_out);

    if (build_rc == 0) {
        test_cli_validation_and_negatives();
    }

    remove("netincome_bin");
    printf("\nSummary: %d passed, %d failed\n", passed, failed);
    return failed ? 1 : 0;
}