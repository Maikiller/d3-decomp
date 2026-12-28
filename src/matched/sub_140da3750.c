typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
typedef struct { u32 n; int pad; u8 *data; } S;
void sub_140da3750(S *s, u32 i) {
    if (i < s->n) {
        u8 *p = s->data + ((int)i >> 3);
        *p &= (u8)~(0x80 >> (i & 7));
    }
}
