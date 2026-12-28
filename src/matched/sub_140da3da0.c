typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
typedef struct { u32 n; int pad; u8 *data; } S;
int sub_140da3da0(S *s, int i) {
    if ((u32)i >= s->n) return 0;
    return s->data[i >> 3] & (0x80 >> (i & 7));
}
