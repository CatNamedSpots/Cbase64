#include <stdio.h>
#include <string.h>
#include "base64.h"

int main(void)
{
    const char* data = "AA";
    char* b = b64(data, strlen(data));

    if (b == NULL) {
        printf("Returned null");
        return 1;
    }

    printf("%s\n", b);
    return 0;
}
