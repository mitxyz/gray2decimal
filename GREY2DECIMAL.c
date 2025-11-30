#include <stdio.h>
#include <string.h>
// Function to manually calculate 2 to the power of 'p'
int power_of_two(int p) {
 if (p == 0) return 1;
 int value = 1;
 for (int i = 0; i < p; i++) {
 value *= 2;
 }
 return value;
}
int main() {
 char gray[50];
 int binary[50], n;
 int i;
 printf("Enter Gray code: ");
 scanf("%s", gray);
 // --- 1. VALIDATION ---
 for (n = 0; gray[n] != '\0'; n++) {
 if (gray[n] != '0' && gray[n] != '1') {
 printf("Invalid input! Only '0' and '1' allowed.\n");
 return 1;
 }
 }
 if (n < 1) {
 printf("Gray code must have at least 1 bit!\n");
 return 1;
 }
 printf("\n--- Gray to Binary Conversion (Dry Run) ---\n");
 // --- 2. GRAY to BINARY CONVERSION ---
 // The Most Significant Bit (MSB)
 binary[0] = gray[0] - '0';
 printf("Step 1 (MSB): B[0] = G[0] = %d\n", binary[0]);
 // Loop for the rest of the bits
 for (i = 1; i < n; i++) {
 int currentGrayBit = gray[i] - '0';
 // B_i = B_(i-1) XOR G_i
 binary[i] = binary[i - 1] ^ currentGrayBit;
 printf("Step %d: B[%d] = B[%d] XOR G[%d] = %d XOR %d = %d\n",
 i + 1, i, i - 1, i, binary[i - 1], currentGrayBit, binary[i]);
 }
 printf("\nBinary Equivalent: ");
 for(i = 0; i < n; i++) {
 printf("%d", binary[i]);
 }
 printf("\n");
 printf("\n--- Binary to Decimal Conversion ---\n");
 // --- 3. BINARY to DECIMAL CONVERSION (Detailed Output) ---
 int decimal = 0;
 // Output line 1: The positional expression (1 * 2^n + 0 * 2^n-1 + ...)
 printf("=> ");
 for (i = 0; i < n; i++) {
 int p = n - 1 - i;
 printf("%d x 2^%d", binary[i], p);
 if (i < n - 1) {
 printf(" + ");
 }
 }
 printf("\n");
 // Output line 2: The calculated products (1 * 2048 + 0 * 1024 + ...)
 printf("= ");
 for (i = 0; i < n; i++) {
 int p = n - 1 - i;
 int value = power_of_two(p);
 printf("%d x %d", binary[i], value);
 if (i < n - 1) {
 printf(" + ");
 }
 }
 printf("\n");
 // Output line 3: The final sum (2048 + 0 + 256 + ...) and final decimal value
 printf("= ");
 int first_term = 1;
 for (i = 0; i < n; i++) {
 int p = n - 1 - i;
 int value = power_of_two(p);
 int product = binary[i] * value;
 if (product > 0) {
 if (!first_term) {
 printf(" + ");
 }
 printf("%d", product);
 decimal += product;
 first_term = 0;
 }
 }
 printf("\n");
 printf("= (%d)10\n", decimal);
 return 0;
}
