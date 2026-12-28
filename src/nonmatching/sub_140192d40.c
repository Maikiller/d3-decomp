#include <string.h>
__int64 *sub_140192d40(__int64 *first, __int64 *last, __int64 *dest)
{
    size_t n = last - first;
    if (n) {
        memmove(dest, first, n * 8);
        return dest + n;
    }
    return n + dest;
}
