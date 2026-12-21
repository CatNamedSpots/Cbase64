#include "base64.h"
#include <stdint.h>
#include <string.h>

// 23:02, 20/12/2016. CatNamedSpots:
// First 2? last 2. Last 6? first 6... good naming convention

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

size_t get_remainder_count(char* b64_string, size_t length) {
    size_t counter = 0;

    for (size_t i = 0; i < length; i++) {
        if (b64_string[i] == '=') {
            counter += 1;
        }
    }

    return counter;
}


// 00111111 00111111 00111111 00111111
// 4 sextant = 3 bytes
void four_sextet_to_three_bytes(uint8_t sextet[4], uint8_t byte[3]) {
    byte[0] = (sextet[0] << 2) | (sextet[1] >> 4);
    byte[1] = ((sextet[1] & LAST_FOUR_BITS) << 4) | (sextet[2] >> 2);
    byte[2] = ((sextet[2] & LAST_TWO_BITS) << 6) | sextet[3];
}

size_t char_to_b64_index(char chr) {
    for (size_t i = 0; i < sizeof(BASE64_ALPHABET); i++) {
        if (BASE64_ALPHABET[i] == chr) {
            return i;
        }
    }

    return 0;
}

uint8_t* from_b64(char* b64_string, size_t length) {
    size_t remainder = get_remainder_count(b64_string, length);
    size_t length_minus_remainder = length - (remainder ? 4 : 0);
    size_t sextant_groups_count = length_minus_remainder / 4;
    size_t bytes_count = sextant_groups_count * 3;
    size_t total_bytes = bytes_count + (remainder ? 3 - remainder : 0);

    uint8_t* bytes_buffer = (uint8_t*) malloc(total_bytes);

    size_t j = 0;

    for (size_t i = 0; i < length_minus_remainder; i += 4) {
        uint8_t temp_sextet[4];



        for (size_t k = 0; k < 4; k++) {
            temp_sextet[k] = char_to_b64_index(b64_string[i + k]);
        }

        four_sextet_to_three_bytes(temp_sextet, bytes_buffer + j);

        j += 3;
    }

    if (remainder > 0) {
        uint8_t temp_sextet[4] = {0};
        uint8_t temp_bytes[3];

        for (size_t k = 0; k < 4 - remainder; k++) {
            temp_sextet[k] = char_to_b64_index(
                b64_string[length_minus_remainder + k]
            );
        }

        four_sextet_to_three_bytes(temp_sextet, temp_bytes);

        memcpy(bytes_buffer + j, temp_bytes, 3 - remainder);

        j += 3 - remainder;
    }

    return bytes_buffer;
}
