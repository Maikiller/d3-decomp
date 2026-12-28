#include <string.h>
typedef struct { char bytes[128];
} Item;
Item *F(Item *first, Item *last, Item *dst)
{
    size_t n = last - first;
    if (n) memmove(dst, first, n * sizeof(Item));
    return dst + n;
}
