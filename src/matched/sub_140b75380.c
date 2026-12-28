typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { u64 a, b; char *buf; u64 cap; u64 len; } W;
void sub_140b75380(W *w, char *s, u64 n)
{
    char *d = w->buf + w->len, *e = w->buf + w->cap; u64 i;
    for (i = 0; i < n; i++) {
        char c = s[i];
        if (!c) break;
        if (d < e) *d++ = c;
    }
    w->len = d - w->buf;
}
