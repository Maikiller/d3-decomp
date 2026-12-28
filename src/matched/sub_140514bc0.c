typedef unsigned __int64 u64;
struct P { u64 h; char d[1]; };
struct I { virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15(); virtual int m(int v); };
int sub_14019cd20(void *p);
I *sub_140197d90(void *p);
char *sub_140197f70(void *p);
void sub_1401ba4e0(void *t, u64 h, char *d);
void sub_140514bc0(char *a, void *x)
{
    if (sub_14019cd20(x) && sub_140197d90(x)->m(0x16)) {
        P *s = (P *)(a + 0x30);
        P *t = (P *)(sub_140197f70(x) + 0xfa8);
        if (t != s)
            sub_1401ba4e0(t, s->h, s->d);
    }
}
