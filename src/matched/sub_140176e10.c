typedef unsigned long long u64; typedef long long i64;
typedef struct S { char* data; u64 len; u64 cap : 63; u64 flag : 1; } S;
extern const char g_140fcd0f0[];
char* sub_140175bf0(u64, const char*, int);
void sub_140175be0(void*);
void* memcpy(void*, const void*, u64);
#pragma function(memcpy)
void sub_140176e10(S* s, u64 n)
{
    if (n > s->cap) {
        char* p;
        u64 c = s->cap + ((s->cap >> 1) & 0x3fffffffffffffffULL);
        if (c < n) c = n;
        s->cap = c;
        p = sub_140175bf0(c + 1, g_140fcd0f0, 0x34);
        if (s->len + 1) memcpy(p, s->data, s->len + 1);
        if (!s->flag) sub_140175be0(s->data);
        s->flag = 0;
        s->data = p;
    }
}
