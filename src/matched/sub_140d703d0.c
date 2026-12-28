typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
typedef struct { char p[0x38]; u8 *cursor; u8 *limit; } S;
u32 sub_140d703d0(S *s) {
    u8 *p;
    u32 result = 0;
    p = s->cursor;
    if (p + 3 < s->limit) {
        p += 4;
        result = ((u32)p[-1] << 24) | ((u32)p[-2] << 16) | ((u32)p[-3] << 8) | (u32)p[-4];
    }
    s->cursor = p;
    return result;
}
