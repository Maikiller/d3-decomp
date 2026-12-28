typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
typedef struct { char p[0x38]; u8 *cursor; u8 *limit; } S;
char sub_140d70360(S *s) {
    char result;
    result = 0;
    if (s->cursor < s->limit) result = (char)*s->cursor++;
    return result;
}
