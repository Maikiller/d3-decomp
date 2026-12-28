#include <string.h>
#pragma intrinsic(memcpy)
void sub_14051cca0(unsigned *dst, unsigned w, unsigned h, unsigned stride, unsigned *src)
{
    unsigned extra = stride - w;
    unsigned x, y;
    if (!extra) { memcpy(dst, src, (size_t)(h * w) << 2); return; }
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) *dst++ = *src++;
        dst += extra;
    }
}
