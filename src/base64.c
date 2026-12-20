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

typedef struct {
    const uint8_t* bytes;
    size_t data_length; // bytes buffer length
    size_t remainder; // remainder of bytes when / 3
    size_t sextets_count; // number of sextenets
    size_t final_b64_size; //
} b64_data_t;



b64_data_t create_b64_data_t(const void* data, size_t data_length) {
    b64_data_t response = {0};

    response.bytes = (const uint8_t*) data;
    response.data_length = data_length;
    response.remainder = data_length % 3;
    response.sextets_count = (data_length / 3) + (response.remainder ? 2 : 0);
    response.final_b64_size = response.sextets_count + (response.remainder ? 2 : 0) + 1 ;

    return response;
}

void three_bytes_to_sextets(const uint8_t bytes[3], uint8_t sextets[4]) {
    sextets[0] = (bytes[0] & FIRST_SIX_BITS) >> 2;
    sextets[1] = ((bytes[0] & LAST_TWO_BITS) << 4) | ((bytes[1] & FIRST_FOUR_BITS) >> 4);
    sextets[2] = ((bytes[1] & LAST_FOUR_BITS) << 2) | ((bytes[2] & FIRST_TWO_BITS) >> 6);
    sextets[3] = (bytes[2] & LAST_6_BITS);
}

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


uint8_t* create_sextets_buffer(b64_data_t b64_data) {
    uint8_t* sextets = malloc(b64_data.sextets_count * sizeof(uint8_t));
    if (sextets == NULL) {
        return NULL;
    }

    size_t sextet_index = 0;

    for (size_t i = 0; i < b64_data.sextets_count - b64_data.remainder; i += 3) {
        three_bytes_to_sextets(b64_data.bytes + i, sextets + sextet_index);

        sextet_index += 4; // for every block (3 bytes) incrememented, 4 sextets are created
    }

    switch (b64_data.remainder) {
        case 1:
            one_byte_to_sextets(b64_data.bytes + b64_data.data_length - 1, sextets);
            break;
        case 2:
            two_bytes_to_sextets(b64_data.bytes + b64_data.data_length - 2, sextets);
            break;
    }

    return sextets;
}

char* sextets_buffer_to_chars(uint8_t* sextet_buffer, size_t sextet_buffer_length, b64_data_t b64_data) {
    char* buffer = malloc(b64_data.final_b64_size * sizeof(char));
    if (buffer == NULL) {
        return NULL;
    }

    for (size_t i = 0; i < sextet_buffer_length; i++) {
        buffer[i] = BASE64_ALPHABET[sextet_buffer[i]];
    }
    for (size_t i = 0; i < b64_data.final_b64_size; i++) {
        printf("%02X ", (unsigned int)(unsigned char)buffer[i]);
    }
    printf("\n %ld final_b64_size \n", b64_data.remainder );
    // memset(buffer + b64_data.final_b64_size - b64_data.remainder, '=', b64_data.remainder);
    for (size_t i = 0; i < b64_data.final_b64_size; i++) {
        printf("%02X ", (unsigned int)(unsigned char)buffer[i]);
    }
    printf("\n");
    return buffer;
}

char* b64(const void* original_data_buffer_pointer, size_t data_length) {
    b64_data_t b64_data = create_b64_data_t(original_data_buffer_pointer, data_length);
    uint8_t* sextets = create_sextets_buffer(b64_data);
    if (sextets == NULL) {
        printf("Sextets null");
        return NULL;
    }

    char* finalb64 = sextets_buffer_to_chars(sextets, b64_data.sextets_count, b64_data);
    if (finalb64 == NULL) {
        printf("finalb64 null");
        return NULL;
    }

    return finalb64;
}
