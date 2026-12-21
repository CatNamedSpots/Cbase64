#ifndef CB64_LIB_H_
#define CB64_LIB_H_

#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

char* b64(const void* bytes, size_t bytes_length);
size_t get_remainder_count(char* b64_string, size_t length);
uint8_t* from_b64(char* b64_string, size_t length);

#endif
