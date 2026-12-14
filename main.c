#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX 200

// Printable ASCII punctuation characters supported by this cipher.
const char symbols[] = "!\\\"#$%&'()*+,-./:;<=>?@[\\\\]^_`{|}~";

// Encrypt or decrypt text using the same key.
void processText(char str[], int key, int choice)
{
    int symbolCount = (int)strlen(symbols);

    for (int i = 0; str[i] != '\\0'; i++)
    {
        unsigned char ch = (unsigned char)str[i];

        // Uppercase letters (A-Z)
        if (ch >= 'A' && ch <= 'Z')
        {
            if (choice == 1)
                str[i] = 'A' + (ch - 'A' + key) % 26;
            else
                str[i] = 'A' + (ch - 'A' - key + 26) % 26;
        }
        // Lowercase letters (a-z)
        else if (ch >= 'a' && ch <= 'z')
        {
            if (choice == 1)
                str[i] = 'a' + (ch - 'a' + key) % 26;
            else
                str[i] = 'a' + (ch - 'a' - key + 26) % 26;
        }
        // Digits (0-9)
        else if (ch >= '0' && ch <= '9')
        {
            int shift = key % 10;

            if (choice == 1)
                str[i] = '0' + (ch - '0' + shift) % 10;
            else
                str[i] = '0' + (ch - '0' - shift + 10) % 10;
        }
        // Supported printable ASCII punctuation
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
                    pos = (pos - shift + symbolCount) % symbolCount;

                str[i] = symbols[pos];
            }
            // Spaces and any unsupported characters remain unchanged.
        }
    }
}

// Read a line and detect input that exceeds the destination buffer.
int readLine(char buffer[], size_t size)
{
    if (fgets(buffer, (int)size, stdin) == NULL)
        return 0;

    size_t len = strlen(buffer);

    if (len > 0 && buffer[len - 1] == '\\n')
    {
        buffer[len - 1] = '\\0';
        return 1;
    }

    if (!feof(stdin))
    {
        int ch;
        while ((ch = getchar()) != '\\n' && ch != EOF) {}
        return -1;
    }

    return 1;
}

// Parse a whole-number input, allowing surrounding whitespace.
int parseInteger(const char input[], long *value)
{
    char *end;
    long parsed = strtol(input, &end, 10);

    if (end == input)
        return 0;

    while (isspace((unsigned char)*end))
        end++;

    if (*end != '\\0')
        return 0;

    *value = parsed;
    return 1;
}

int main(void)
{
    char str[MAX];
    char input[50];
    long value;
    int key, choice;

    /*
    ========================================
          PASSWORD ENCRYPTION APP
    ========================================

    INPUT GUIDELINES:
    - Uppercase letters: A-Z
    - Lowercase letters: a-z
    - Digits: 0-9
    - Printable ASCII punctuation from the
      symbols[] set above
    - Spaces and unsupported characters are
      left unchanged.
    - Key must be a whole number from 1 to 25.
    - Use the same key to decrypt the result.

    DISCLAIMER:
    This is a learning/demo cipher, not secure
    encryption. Do not use it to protect real
    passwords or sensitive information.

    ========================================
    */

    printf("\n========================================");
    printf("\n       PASSWORD ENCRYPTION APP");
    printf("\n========================================");
    printf("\n\n1. Encrypt Password");
    printf("\n2. Decrypt Password");
    printf("\n\nEnter your choice: ");

    int status = readLine(input, sizeof(input));
    if (status != 1 || !parseInteger(input, &value) ||
        (value != 1 && value != 2))
    {
        printf("\nInvalid choice! Enter 1 or 2.\\n");
        return 1;
    }
    choice = (int)value;

    printf("\nEnter encryption key (1-25): ");
    status = readLine(input, sizeof(input));

    if (status != 1 || !parseInteger(input, &value) ||
        value < 1 || value > 25)
    {
        printf("\nInvalid key! Key must be a whole number from 1 to 25.\\n");
        return 1;
    }
    key = (int)value;

    printf("\nEnter your text: ");
    status = readLine(str, sizeof(str));

    if (status == 0)
    {
        printf("\nCould not read input.\\n");
        return 1;
    }
    if (status == -1)
    {
        printf("\nInput is too long (maximum 199 characters).\\n");
        return 1;
    }
    if (str[0] == '\\0')
    {
        printf("\nInput cannot be empty!\\n");
        return 1;
    }

    processText(str, key, choice);

    if (choice == 1)
        printf("\nEncrypted Text: %s", str);
    else
        printf("\nDecrypted Text: %s", str);

    printf("\n\nProcess completed.\\n");
    return 0;
}
