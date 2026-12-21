#include "base64.h"

#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void test_base64(const char *input, const char *expected)
{
    size_t input_length = strlen(input);

    // Test encoding
    char *encoded = b64(input, input_length);
    assert(encoded != NULL);
    assert(strcmp(encoded, expected) == 0);

    // Test decoding
    uint8_t *decoded = from_b64(encoded, strlen(encoded));
    assert(decoded != NULL);
    printf("Input: %s\n", input);
    printf("Encoded: %s\n", encoded);

    for (size_t i = 0; i < input_length; i++) {
        printf("Byte %zu: expected 0x%02X, got 0x%02X\n",
               i, (unsigned int)(unsigned char)input[i],
               (unsigned int)decoded[i]);
    }

    fflush(stdout);
    assert(memcmp(decoded, input, input_length) == 0);

    // Test re-encoding
    char *reencoded = b64(decoded, input_length);
    assert(reencoded != NULL);

    assert(strcmp(reencoded, expected) == 0);

    printf("[PASS] %-10s -> %-12s -> %.*s\n",
           input, encoded, (int)input_length, (const char *)decoded);

    free(encoded);
    free(decoded);
    free(reencoded);
}

static void test_remainder_count(void)
{
    assert(get_remainder_count("TWFu", 4) == 0);
    assert(get_remainder_count("TWE=", 4) == 1);
    assert(get_remainder_count("TQ==", 4) == 2);

    printf("[PASS] Padding count\n");
}

int main(void)
{
    test_remainder_count();

    test_base64("f",      "Zg==");
    test_base64("fo",     "Zm8=");
    test_base64("foo",    "Zm9v");
    test_base64("foob",   "Zm9vYg==");
    test_base64("fooba",  "Zm9vYmE=");
    test_base64("foobar", "Zm9vYmFy");

    test_base64("M",      "TQ==");
    test_base64("Ma",     "TWE=");
    test_base64("Man",    "TWFu");
    test_base64("caac",   "Y2FhYw==");

    printf("\nAll tests passed.\n");

    return EXIT_SUCCESS;
}
