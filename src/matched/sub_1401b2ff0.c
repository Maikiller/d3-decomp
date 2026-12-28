#include <string.h>
struct E { char b[16]; };
E* f(E* first, E* last, E* dest)
{
    unsigned __int64 n = last - first;
    if (n) memmove(dest, first, n * sizeof(E));
    return dest + n;
}
