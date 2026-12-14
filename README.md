# Password Encryption App using C

A beginner-friendly C console application that demonstrates reversible text transformation with a user-provided key. It supports uppercase letters, lowercase letters, digits, and a defined set of printable ASCII punctuation characters.

> **Educational-use disclaimer:** This project uses a simple custom rotation cipher. It is not modern cryptography and must not be used to secure real passwords, accounts, or sensitive information.

## Features

- Encrypt or decrypt text from the console.
- Supports uppercase letters (`A-Z`) and lowercase letters (`a-z`).
- Supports digits (`0-9`).
- Supports printable ASCII punctuation listed in the program's `symbols[]` array.
- Leaves spaces and unsupported characters unchanged.
- Validates the menu choice and key.
- Accepts keys from **1 to 25**.
- Uses the same key to reverse the transformation.

## Input guidelines

- Enter a non-empty line of text (up to 199 characters).
- Letters, digits, and supported punctuation are transformed within their own character groups.
- Spaces are preserved.
- The key must be a whole number from 1 through 25.
- To decrypt, select **2** and enter the exact same key used for encryption.

## Files

- `main.c` — application source code.
- `.gitignore` — ignores common compiled C outputs and editor files.
- `LICENSE` — MIT License.

## Requirements

- A C compiler such as GCC or Clang.
- A terminal or command prompt.

## Compile and run

### Linux / macOS

```bash
gcc -std=c11 -Wall -Wextra -pedantic main.c -o password-encryption
./password-encryption
```

### Windows (MinGW GCC)

```bash
gcc -std=c11 -Wall -Wextra -pedantic main.c -o password-encryption.exe
password-encryption.exe
```

## Example

The following example uses the sample input `nf89@#1` with key `9`:

```text
1. Encrypt Password
2. Decrypt Password

Enter your choice: 1
Enter encryption key (1-25): 9
Enter your text: nf89@#1

Encrypted Text: wo78},0
```

To reverse it, choose option `2`, enter key `9`, and provide `wo78},0`. The result is:

```text
Decrypted Text: nf89@#1
```

## How it works

Each supported character is rotated within its own group:

- Letters rotate through 26 characters.
- Digits rotate through 10 characters.
- Supported punctuation rotates through the characters in `symbols[]`.

Because the groups are separate, a transformed letter remains a letter, a digit remains a digit, and a supported punctuation character remains punctuation. Applying the reverse rotation with the same key restores the original text.

## Limitations and security

This program is intended for learning C programming concepts such as functions, loops, conditionals, ASCII character handling, input validation, and modular arithmetic.

It does **not** provide secure password storage or secure communication. The transformation is deterministic and easy to reverse or break. Do not enter real account passwords or confidential data.

## License

This project is licensed under the MIT License. See [LICENSE](LICENSE) for details.
