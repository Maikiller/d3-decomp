typedef unsigned __int64 u64;
struct P { u64 h; char d[0x208]; };
struct P *sub_140194dd0(struct P *o, void *a, void *b, int n);
void sub_1401ba4e0(void *t, u64 h, char *d);
void sub_14051c7d0(char *a)
{
    struct P tmp;
    struct P *e = sub_140194dd0(&tmp, a + 0x450, a + 0x30, 0x83);
    if ((struct P *)(a + 0xa60) != e)
        sub_1401ba4e0(a + 0xa60, e->h, e->d);
}
