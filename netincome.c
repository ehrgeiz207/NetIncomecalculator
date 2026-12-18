#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// PAYE (Pay As You Earn Tax)
#define PERSONAL_RELIEF 2400.0
#define MIN_TAXABLE_INCOME 24001.0

/* Mandatory Deductions
 * NSSF = Pension
 * SHIF = Health insurance
 * Housing Levy = Affordable Housing
 */
#define NSSF_RATE 0.06
#define NSSF_UPPER_LIMIT 108000.0 // NSSF maximum contribution
#define SHIF_RATE 0.0275
#define SHIF_MINIMUM 300.0        // SHIF minimum contribution
#define HOUSING_LEVY_RATE 0.015

typedef struct {
    double width; // size of the band in KES; negative means "no upper limit"
    double rate;  // tax rate for this band
} Band;

static const Band bands[] = {
    { 24000.0,  0.10 },
    { 8333.0,   0.25 },
    { 467667.0, 0.30 },
    { 300000.0, 0.325 },
    { -1.0,     0.35 }
};
static const int num_bands = sizeof(bands) / sizeof(bands[0]);

static void trim_newline(char* str) {
    size_t len = strlen(str);
    while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r')) {
        str[--len] = '\0';
    }
}


static int parse_double(const char* text, double* out) {
    if (text == NULL || *text == '\0') {
        return 0;
    }
    errno = 0;
    char* end = NULL;
    double val = strtod(text, &end);
    if (errno == ERANGE || end == text || *end != '\0' || !isfinite(val)) {
        return 0;
    }
    *out = val;
    return 1;
}

//Month input
static int parse_months(const char* text, int* out) {
    if (text == NULL || *text == '\0') {
        return 0;
    }
    errno = 0;
    char* end = NULL;
    long val = strtol(text, &end, 10);
    if (errno == ERANGE || end == text || *end != '\0' || val <= 0 || val > INT_MAX) {
        return 0;
    }
    *out = (int)val;
    return 1;
}

static int prompt_line(const char* prompt, char* buf, size_t size) {
    printf("%s", prompt);
    fflush(stdout);
    if (fgets(buf, (int)size, stdin) == NULL) {
        return 0;
    }
    trim_newline(buf);
    return 1;
}

// Round a money amount to 2 decimal places
static double round_to_cents(double value) {
    return round(value * 100.0) / 100.0;
}

//NSSF= 6% of pay, up to the upper earnings limit (max KES 6,480)
static double nssf(double salary) {
    double pensionable = salary > NSSF_UPPER_LIMIT ? NSSF_UPPER_LIMIT : salary;
    return round_to_cents(pensionable * NSSF_RATE);
}

// SHIF: 2.75% of gross salary . Minimum payment KES 300
static double shif(double salary) {
    if (salary <= 0.0) {
        return 0.0;
    }
    double amount = salary * SHIF_RATE;
    if (amount < SHIF_MINIMUM) {
        amount = SHIF_MINIMUM;
    }
    return round_to_cents(amount);
}

// Affordable Housing Levy: 1.5% of gross salary
static double housing_levy(double salary) {
    return round_to_cents(salary * HOUSING_LEVY_RATE);
}

// Tax before relief, and for each band
static double gross_tax(double income) {
    double tax = 0.0;
    double remaining = income;

    for (int i = 0; i < num_bands && remaining > 0.0; i++) {
        double slice = remaining;
        if (bands[i].width >= 0.0 && slice > bands[i].width) {
            slice = bands[i].width;
        }
        tax += slice * bands[i].rate;
        remaining -= slice;
    }
    return tax;
}

// PAYE payable for one month on taxable income, after personal relief
static double monthly_paye(double taxable) {
    if (taxable < MIN_TAXABLE_INCOME) {
        return 0.0;
    }
    double tax = gross_tax(taxable) - PERSONAL_RELIEF;
    if (tax < 0.0) {
        tax = 0.0;
    }
    return round_to_cents(tax);
}

int main(int argc, char* argv[]) {
    double salary = 0.0;
    int months = 0;

    if (argc == 3) {
        if (!parse_double(argv[1], &salary) || !parse_months(argv[2], &months)) {
            fprintf(stderr, "Error: salary must be a valid number and months must be a positive whole number.\n");
            return 1;
        }
    }
    else if (argc == 1) {
        char buf[128];
        if (!prompt_line("Enter the monthly salary (KES): ", buf, sizeof(buf)) || !parse_double(buf, &salary)) {
            fprintf(stderr, "Invalid number.\n");
            return 1;
        }
        if (!prompt_line("Enter the number of months: ", buf, sizeof(buf)) || !parse_months(buf, &months)) {
            fprintf(stderr, "Error: months must be a positive whole number.\n");
            return 1;
        }
    }
    else {
        fprintf(stderr, "Usage: %s [<monthly_salary> <months>]\n", argv[0]);
        return 1;
    }

    if (salary < 0.0) {
        fprintf(stderr, "Error: salary cannot be negative.\n");
        return 2;
    }

    double nssf_amount = nssf(salary);
    double shif_amount = shif(salary);
    double levy_amount = housing_levy(salary);

    // NSSF, SHIF and the Housing Levy are deducted before PAYE is worked out
    double taxable = salary - nssf_amount - shif_amount - levy_amount;
    double paye = monthly_paye(taxable);

    double net_per_month = salary - nssf_amount - shif_amount - levy_amount - paye;

    // Warn when the mandatory contributions are more than the salary
    if (net_per_month < 0.0) {
        fprintf(stderr, "Warning: the salary does not cover the minimum monthly contributions "
            "(NSSF, SHIF and Housing Levy come to KES %.2f), so the result is negative.\n",
            nssf_amount + shif_amount + levy_amount);
    }

    double total = net_per_month * months;




    printf("Total net income : KES %.2f\n", total);
    return 0;
}