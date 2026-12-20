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
    size_t remainder;
    size_t blocks;
    size_t sextets_count;
    size_t encoded_length;
    size_t final_b64_size;
} b64_data_t;

b64_data_t create_b64_data_t(const void* data, size_t data_length) {
    b64_data_t response = {0};

    response.bytes = (const uint8_t*) data;
    response.remainder = data_length % 3;
    response.blocks = data_length / 3; // number of blocks (0 if data_length < 3)
    response.sextets_count = response.blocks * 4; // number of sextets, 4 sextets per block
    response.encoded_length = response.sextets_count + (response.remainder ? 4 : 0);
    response.final_b64_size = response.encoded_length + 1;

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

void sextets_to_chars_array(const uint8_t* sextets, char* output, size_t starting_index, size_t length) {
    for (size_t i = starting_index; i < length; i++) {
        output[i] = BASE64_ALPHABET[sextets[i]];
    }
}

uint8_t* create_sextets_buffer(b64_data_t b64_data) {
    uint8_t* sextets = malloc(b64_data.encoded_length * sizeof(uint8_t));
    if (sextets == NULL) {
        return NULL;
    }

    size_t sextet_index = 0;

    for (size_t i = 0; i < b64_data.sextets_count - b64_data.remainder; i += 3) {
        three_bytes_to_sextets(bytes + i, sextets + sextet_index);

        sextet_index += 4;
    }

    return sextets;
}

void create_remainder_buffer(uint8_t buffer*) {

}

char* b64(const void* data, size_t data_length) {
    b64_data_t b64_data = create_b64_data_t(data, data_length);

    uint8_t* sextets_buffer = create_sextets_buffer(b64_data);

}

// turns a buffer of bytes into b64
char* b64(const void* data, size_t data_length) {
    b64_data_t


    printf("\n\ndata_length: %ld,\nremainder: %ld, \nblocks: %ld, \nsextets_size: %ld, \nencoded_length: %ld, \nfinal_b64_size %ld\n", data_length, remainder, blocks, sextets_size, encoded_length, final_b64_size);

    uint8_t* sextets = malloc(encoded_length * sizeof(uint8_t));
    if (sextets == NULL) {
        return NULL;
    }



    uint8_t sextets_buffer[2];
    switch (remainder) {
        case 1:
            one_byte_to_sextets(bytes + data_length - 1, sextets_buffer);
            break;
        case 2:
            two_bytes_to_sextets(bytes + data_length - 2, sextets_buffer);
            break;
    }

    char* final_b64 = malloc(final_b64_size);
    if (final_b64 == NULL) {
        return NULL;
    }

    // memcpy(sextets + encoded_length - remainder, sextets_buffer, 2);

    char buf[2 + remainder];
    memset(buf, 0, 2 + remainder);
    sextets_to_chars_array(sextets_buffer, buf, 0, 2 + remainder - 1);
    memset(buf, )

    printf("\n test buffer: %s  \n", buf);

    sextets_to_chars_array(sextets, final_b64, 0, encoded_length);
    // memset(final_b64 + final_b64_size + remainder - 4, '=', remainder);


    free(sextets);
    return final_b64;
}
