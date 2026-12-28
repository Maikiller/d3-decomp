typedef unsigned __int64 u64;
typedef __int64 i64;
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct S { char *p; u64 len; u64 cap; char buf[0x20]; } S;
void sub_140ab7620(S *f, S *l)
{
    for (; f != l; ++f) {
        f->len = 0;
        f->p = f->buf;
        f->cap = 0x800000000000000full;
        *(short *)f->buf = 0;
    }
}
