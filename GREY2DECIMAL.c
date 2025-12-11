#include <stdio.h>
#include <string.h>
#include <math.h>

int main() {
    char gray[33];   // 32 bits + 1 for '\0'
    int binary[32];  // 32 bits
    int n;

    printf("Enter Gray code : ");
    scanf("%s", gray);

    // ----------- VALIDATION -------------
    n = strlen(gray);

    // Max bits check
    if (n > 32) {
        printf("\nError: Maximum 32 bits allowed!\n");
        return 1;
    }

    // Min bits check
    if (n < 2) {
        printf("\nError: Gray code must have at least 2 bits!\n");
        return 1;
    }

    //Only 0's and 1's allowed
    for (int i = 0; i < n; i++) {
        if (gray[i] != '0' && gray[i] != '1') {
                printf("\nError: Invalid character/s. Only 0's and 1's allowed!\n");
            return 1;
        }
    }

    // ----------- PRINT BIT POSITIONS -------------
    printf("\nBit Positions (left = highest index):\n");
    for (int i = 0; i < n; i++) {
        printf("g%d = %c\n", (n - 1) - i, gray[i]);
    }

    // ----------- GRAY → BINARY -------------
    printf("\n--- Gray to Binary Conversion ---\n\n");

    // MSB
    binary[0] = gray[0] - '0';
    printf("Step 1 (MSB): b%d = g%d = %d\n", n - 1, n - 1, binary[0]);

    // Remaining bits
    for (int i = 1; i < n; i++) {
        int g = gray[i] - '0';
        binary[i] = binary[i - 1] ^ g;
        printf("Step %d: b%d = b%d XOR g%d = %d XOR %d = %d\n",
               i + 1,
               (n - 1) - i,
               (n - 1) - (i - 1),
               (n - 1) - i,
               binary[i - 1], g, binary[i]);
    }

    // ----------- PRINT BINARY RESULT -------------
    printf("\nBinary Equivalent: (");
    for (int i = 0; i < n; i++) printf("%d", binary[i]);
    printf(")2\n");

    // ----------- BINARY → DECIMAL -------------
    printf("\n--- Binary to Decimal Conversion ---\n\n");

    // Step 1: show expression with powers
    printf("=> ");
    for (int i = 0; i < n; i++) {
        int p = (n - 1) - i;
        printf("(%d * 2^%d)", binary[i], p);
        if (i < n - 1) printf(" + ");
    }
    printf("\n");

    // Step 2: replace with real values
    printf("= ");
    for (int i = 0; i < n; i++) {
        int p = (n - 1) - i;
        int value = pow(2,p);
        printf("(%d * %d)", binary[i], value);
        if (i < n - 1) printf(" + ");
    }
    printf("\n");

    // Step 3: final sum
    printf("= ");
    int decimal = 0;
    int firstPrinted = 0;

    for (int i = 0; i < n; i++) {
        int p = (n - 1) - i;
        int value = pow(2,p);
        int prod = binary[i] * value;

        if (prod > 0) {
            if (firstPrinted) printf(" + ");
            printf("%d", prod);
            decimal += prod;
            firstPrinted = 1;
        }
    }
    printf("\n");

    printf("= (%d)10\n", decimal);
    printf("\nThe Decimal of (%s)graycode is (%d)10.\n",gray,decimal);

    return 0;
}
