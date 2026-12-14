#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX 200

// Special character set
const char symbols[] =
    "!\"#$%&'()*+,-./:;<=>?@[\\]^_`{|}~";

// Encryption and Decryption Function
void processText(char str[], int key, int choice)
{
    int symbolCount = strlen(symbols);

    for (int i = 0; str[i] != '\0'; i++)
    {
        unsigned char ch = (unsigned char)str[i];

        // Uppercase letters
        if (ch >= 'A' && ch <= 'Z')
        {
            if (choice == 1)
                str[i] = 'A' + (ch - 'A' + key) % 26;
            else
                str[i] = 'A' + (ch - 'A' - key + 26) % 26;
        }

        // Lowercase letters
        else if (ch >= 'a' && ch <= 'z')
        {
            if (choice == 1)
                str[i] = 'a' + (ch - 'a' + key) % 26;
            else
                str[i] = 'a' + (ch - 'a' - key + 26) % 26;
        }

        // Numbers
        else if (ch >= '0' && ch <= '9')
        {
            int shift = key % 10;

            if (choice == 1)
                str[i] = '0' + (ch - '0' + shift) % 10;
            else
                str[i] = '0' + (ch - '0' - shift + 10) % 10;
        }

        // Special characters
        else
        {
            const char *ptr = strchr(symbols, ch);

            if (ptr != NULL)
            {
                int pos = (int)(ptr - symbols);
                int shift = key % symbolCount;

                if (choice == 1)
                    pos = (pos + shift) % symbolCount;
                else
                    pos = (pos - shift + symbolCount)
                          % symbolCount;

                str[i] = symbols[pos];
            }

            // Spaces and unsupported characters
            // remain unchanged
        }
    }
}

int main()
{
    char str[MAX];
    char input[50];
    char *end;

    int key, choice;

    /*
    ========================================
          PASSWORD ENCRYPTION APP
    ========================================

    INPUT GUIDELINES:

    1. Uppercase letters (A-Z) supported.
    2. Lowercase letters (a-z) supported.
    3. Numbers (0-9) supported.
    4. Printable special characters supported.
    5. Spaces remain unchanged.
    6. Key must be between 1 and 25.

    IMPORTANT:
    Use the same key for decryption.

    DISCLAIMER:
    This application uses a custom
    educational cipher.

    It is NOT suitable for protecting
    real-world passwords or sensitive data.

    ========================================
    */

    printf("\n========================================");
    printf("\n       PASSWORD ENCRYPTION APP");
    printf("\n========================================");

    printf("\n\n1. Encrypt Password");
    printf("\n2. Decrypt Password");

    printf("\n\nEnter your choice: ");

    if (fgets(input, sizeof(input), stdin) == NULL)
        return 0;

    long temp = strtol(input, &end, 10);

    while (isspace((unsigned char)*end))
        end++;

    if (end == input || *end != '\0')
    {
        printf("\nInvalid choice!");
        return 0;
    }

    choice = (int)temp;

    if (choice != 1 && choice != 2)
    {
        printf("\nInvalid choice!");
        return 0;
    }

    // KEY INPUT
    printf("\nEnter encryption key (1-25): ");

    if (fgets(input, sizeof(input), stdin) == NULL)
        return 0;

    temp = strtol(input, &end, 10);

    while (isspace((unsigned char)*end))
        end++;

    if (end == input || *end != '\0')
    {
        printf("\nInvalid key! Enter a valid number.");
        return 0;
    }

    if (temp < 1 || temp > 25)
    {
        printf("\nInvalid key! Key must be between 1 and 25.");
        return 0;
    }

    key = (int)temp;

    // PASSWORD INPUT
    printf("\nEnter your password: ");

    if (fgets(str, sizeof(str), stdin) == NULL)
        return 0;

    // Check input length
    if (strchr(str, '\n') == NULL && !feof(stdin))
    {
        printf("\nPassword is too long!");
        return 0;
    }

    str[strcspn(str, "\n")] = '\0';

    if (str[0] == '\0')
    {
        printf("\nPassword cannot be empty!");
        return 0;
    }

    // ENCRYPTION / DECRYPTION
    processText(str, key, choice);

    if (choice == 1)
        printf("\n\nEncrypted Password: %s", str);
    else
        printf("\n\nDecrypted Password: %s", str);

    printf("\n\nProcess Completed Successfully!");

    printf("\n========================================\n");

    return 0;
}
