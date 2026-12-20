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


void one_byte_to_sextets(const uint8_t byte[1], uint8_t sextets[4]) {
    memset(sextets, 0, 4);
    sextets[0] = (byte[0] & FIRST_SIX_BITS) >> 2;
    sextets[1] = (byte[0] & LAST_TWO_BITS) << 4;
}

void two_bytes_to_sextets(const uint8_t bytes[2], uint8_t sextets[4]) {
    memset(sextets, 0, 4);
    sextets[0] = (bytes[0] & FIRST_SIX_BITS) >> 2;
    sextets[1] = ((bytes[0] & LAST_TWO_BITS) << 4) | ((bytes[1] & FIRST_FOUR_BITS) >> 4);
    sextets[2] = ((bytes[1] & LAST_FOUR_BITS) << 2);
}

void three_bytes_to_sextets(const uint8_t bytes[3], uint8_t sextets[4]) {
    sextets[0] = (bytes[0] & FIRST_SIX_BITS) >> 2;
    sextets[1] = ((bytes[0] & LAST_TWO_BITS) << 4) | ((bytes[1] & FIRST_FOUR_BITS) >> 4);
    sextets[2] = ((bytes[1] & LAST_FOUR_BITS) << 2) | ((bytes[2] & FIRST_TWO_BITS) >> 6);
    sextets[3] = (bytes[2] & LAST_6_BITS);
}

void sextant_buffer_to_chars(const uint8_t* sextant_buffer, char* char_buffer, size_t bytes_length) {
    for (size_t i = 0; i < bytes_length; i++) {
        char_buffer[i] = BASE64_ALPHABET[sextant_buffer[i]];
    }
}


char* b64(const void* original_bytes, size_t bytes_length) {
    const uint8_t* bytes = (uint8_t*) original_bytes;
    size_t remainder = bytes_length % 3;
    size_t blocks = bytes_length / 3;
    size_t sextants_size = blocks * 4;
    size_t output_buffer_size = sextants_size + (remainder ? 4 : 0);

    char* output_buffer = (char*) malloc(output_buffer_size);
    if (output_buffer == NULL) {
        return NULL;
    }

    uint8_t* sextants_buffer = (uint8_t*) malloc(sextants_size * sizeof(uint8_t));
    if (sextants_buffer == NULL) {
        return NULL;
    }

    size_t sextant_index = 0;
    for (size_t i = 0; i < bytes_length - remainder; i += 3) {
        three_bytes_to_sextets(bytes + i, sextants_buffer + sextant_index);
        sextant_index += 4;
    }

    sextant_buffer_to_chars(sextants_buffer, output_buffer, sextants_size);

    if (remainder > 0) {
        uint8_t temp_bytes[3] = {0};
        uint8_t temp_sextants[4];

        memcpy(temp_bytes, bytes + bytes_length - remainder, remainder);

        three_bytes_to_sextets(temp_bytes, temp_sextants);
        sextant_buffer_to_chars(temp_sextants, output_buffer + sextant_index, 4);

        for (size_t i = remainder + 1; i < 4; i++) {
            output_buffer[sextant_index + i] = '=';
        }

        sextant_index += 4;
    }

    output_buffer[sextant_index] = '\0';
    return output_buffer;
}
