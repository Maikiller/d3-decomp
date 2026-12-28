typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
typedef struct { char p[0x38]; u8 *cursor; u8 *limit; } S;
u16 sub_140d70420(S *s) {
    u8 *p;
    u16 result = 0;
    p = s->cursor;
    if (p + 1 < s->limit) {
        p += 2;
        result = (u16)(((u16)p[-2] << 8) | (u16)p[-1]);
    }
    s->cursor = p;
    return result;
}
