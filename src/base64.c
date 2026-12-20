#include "base64.h"
#include <stdint.h>
#include <string.h>

#define LAST_6_BITS 0x3F            // 00111111 last 6
#define FIRST_TWO_BITS 0xC0         // 11000000 first 2
#define FIRST_FOUR_BITS 0xF0        // 11110000 first 4
#define LAST_FOUR_BITS 0xF          // 00001111 last 4
#define LAST_TWO_BITS 0x3           // 00000011 last 2
#define FIRST_SIX_BITS 0xFC         // 11111100 first 6

static const char BASE64_ALPHABET[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "abcdefghijklmnopqrstuvwxyz"
    "0123456789+/";

void three_bytes_to_sextets(const uint8_t bytes[3], uint8_t sextets[4]) {
    sextets[0] = (bytes[0] & FIRST_SIX_BITS) >> 2;
    sextets[1] = ((bytes[0] & LAST_TWO_BITS) << 4) | ((bytes[1] & FIRST_FOUR_BITS) >> 4);
    sextets[2] = ((bytes[1] & LAST_FOUR_BITS) << 2) | ((bytes[2] & FIRST_TWO_BITS) >> 6);
    sextets[3] = (bytes[2] & LAST_6_BITS);
}

void sextets_to_char_array(const uint8_t* sextets, char* output, size_t length) {
    for (size_t i = 0; i < length; i++) {
        output[i] = BASE64_ALPHABET[sextets[i]];
    }
}

void add_padding_to_b64(char* data, uint8_t padding, size_t length) {
    if (padding == 0) {
        return;
    }

    memset(data + length - padding, '=', padding);
}

// turns a buffer of bytes into b64
char* b64(const void* data, size_t length) {
    const uint8_t* bytes = data;

    const size_t remainder = length % 3; // 0, 1, 2
    const size_t blocks = length / 3;
    const size_t sextets_size = blocks * 4;
    const size_t final_b64_size = sextets_size + remainder;

    char* final_b64 =  malloc(final_b64_size);
    if (final_b64 == NULL) {
        return NULL;
    }

    uint8_t* sextets = malloc(sextets_size * sizeof(uint8_t));
    if (sextets == NULL) {
        return NULL;
    }

    size_t j = 0;

    for (size_t i = 0; i < length - remainder; i += 3) {
        three_bytes_to_sextets(bytes + i, sextets + j);
        j += 4;
    }

    sextets_to_char_array(sextets, final_b64, sextets_size);
    add_padding_to_b64(final_b64, remainder, final_b64_size);

    free(sextets);
    return final_b64;
}
