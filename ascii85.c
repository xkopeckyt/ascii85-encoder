#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void encodeNumber(uint32_t input)
{
    for (int i = 0; i < 5; i++) {
        uint8_t output = (input % 85) + 33;
        putchar(output);
        input /= 85;
    }
}

int encode(void)
{
    int32_t inputChar;
    uint32_t input = 0;
    int byteCounter = 0;

    while ((inputChar = getchar()) != EOF) {
        byteCounter++;
        input <<= 8;
        input |= (uint8_t) inputChar;

        if (byteCounter == 4) {
            encodeNumber(input);
            byteCounter = 0;
        }
    }

    if (byteCounter != 0) {
        input <<= ((4 - byteCounter) * 8);
        encodeNumber(input);
    }
    putchar('\n');
    return 0;
}

uint64_t integerPow(int number, int exponent)
{
    uint64_t result = 1;
    for (int i = 0; i < exponent; i++) {
        result *= number;
    }
    return result;
}

void writeOut(uint32_t decoded)
{
    for (int i = 0; i < 4; i++) {
        putchar((char) (decoded >> 8 * (3 - i)) & 0xFF);
    }
}

int decode(void)
{
    uint64_t decoded = 0;
    int32_t inputChar;
    int byteCounter = 0;

    while ((inputChar = getchar()) != EOF) {
        if (isspace(inputChar) != 0) {
            continue;
        }
        byteCounter++;
        if (33 > inputChar || inputChar > 117) {
            return 1;
        }
        decoded += (inputChar - 33) * integerPow(85, byteCounter - 1);
        if (byteCounter == 5) {
            if (decoded > UINT32_MAX) {
                return 1;
            }

            writeOut(decoded);
            decoded = 0;
            byteCounter = 0;
        }
    }
    if (byteCounter != 0) {
        return 1;
    }
    return 0;
}

// ================================
// DO NOT MODIFY THE FOLLOWING CODE
// ================================
int main(int argc, char *argv[])
{
    int retcode = 1;

    if (argc == 1 || (argc == 2 && strcmp(argv[1], "-e") == 0)) {
        retcode = encode();
    } else if (argc == 2 && strcmp(argv[1], "-d") == 0) {
        retcode = decode();
    } else {
        fprintf(stderr, "usage: %s [-e|-d]\n", argv[0]);
        return EXIT_FAILURE;
    }

    if (retcode != 0) {
        fprintf(stderr, "an error occurred\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
