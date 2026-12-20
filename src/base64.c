#include "base64.h"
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

void sextets_to_char_array(uint8_t sextets, char* array, size_t size) {
    for (size_t i = 0; i < size; i++) {

    }
}

// turns a buffer of bytes into b64
void b64(const void* data, size_t length) {
    const uint8_t* bytes = data;
    const size_t remainder = length % 3; // 0, 1, 2
    uint8_t sextets[(length - remainder) / 3];

    size_t j = 0;

    for (size_t i = 0; i < length - remainder; i += 3) {
        uint8_t temp_sextets[4];

        three_bytes_to_sextets(bytes + i, temp_sextets);

        memcpy(temp_sextets, &sextets[j], 4);
        j += 4;
    }
}
