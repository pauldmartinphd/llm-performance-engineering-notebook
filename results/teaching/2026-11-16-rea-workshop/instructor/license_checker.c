#include <stdio.h>
#include <string.h>

static int validate_license(const char *candidate)
{
    const char *expected = "LANTERN-ORBIT-731";

    /* Deliberate vulnerability: input controls comparison length */
    size_t n = strlen(candidate);

    return strncmp(candidate, expected, n) == 0;
}

int main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s LICENSE_KEY\n", argv[0]);
        return 2;
    }

    puts("Acme Software License Manager v1.0");
    puts("Checking license...");

    if (validate_license(argv[1])) {
        puts("License accepted. Premium features enabled.");
        return 0;
    }

    puts("Invalid license.");
    return 1;
}
