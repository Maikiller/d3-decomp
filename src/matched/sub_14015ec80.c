typedef unsigned char u8;
typedef struct { u8 *data; unsigned size; } Bits;
unsigned char sub_14015ec80(Bits *b, unsigned pos, unsigned nbits, u8 *src)
{
    unsigned byte, sh, n, rem, i;
    if (pos + nbits > b->size) return 0;
    byte = pos >> 3;
    sh = pos & 7;
    {
        u8 lo = (u8)((1 << sh) - 1);
        n = nbits >> 3;
        if (n) {
            if (!sh) {
                for (i = 0; i < n; i++)
                    b->data[byte++] = *src++;
            } else {
                for (i = 0; i < n; i++) {
                    u8 v = *src++;
                    b->data[byte] &= lo;
                    b->data[byte] |= (u8)(v << sh);
                    byte++;
                    b->data[byte] &= (u8)~lo;
                    b->data[byte] |= (u8)(v >> (8 - sh));
                }
            }
        }
        rem = nbits & 7;
        if (rem) {
            u8 v = *src;
            u8 s = (u8)(v << sh);
            u8 c = b->data[byte];
            if (rem + sh > 8) {
                c &= lo;
                b->data[byte] = c;
                b->data[byte] |= s;
                b->data[byte + 1] &= (u8)(0xff << (rem + sh - 8));
                b->data[byte + 1] |= (u8)(v >> (8 - sh));
            } else {
                u8 m = (u8)(0xff << (rem + sh)) | lo;
                b->data[byte] = c & m;
                b->data[byte] |= s & (u8)~m;
            }
        }
    }
    return 1;
}
