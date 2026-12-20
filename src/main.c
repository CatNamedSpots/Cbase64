#include <stdio.h>
#include "base64.h"

int main(void)
{
    const char* data = "TESTTTTTAAAAAA";
    char* b = b64(data, 15);

    printf("%s\n", b);
    return 0;
}
