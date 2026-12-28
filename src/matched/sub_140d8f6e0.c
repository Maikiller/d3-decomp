typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
typedef struct { char p[0x10]; u16 *t; u32 n; } S;
u16 sub_140d8f6e0(S *s, u32 i) {
    if (i <= s->n) return s->t[i];
    return 0;
}
