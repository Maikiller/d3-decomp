#include <string.h>
void sub_140519220(char *s)
{
    *(int *)(s + 0xb58) = 1;
    memset(s + 0xb68, 0, 8);
    *(int *)(s + 0xb5c) = 1;
    *(int *)(s + 0xb60) = 1;
    *(int *)(s + 0xb64) = -1;
}
