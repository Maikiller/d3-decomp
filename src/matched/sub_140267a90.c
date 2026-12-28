struct Str { __int64 id; char name[0x208]; };
extern void sub_1401eacc0(void *a, int b);
extern Str *sub_1401ba3b0(void);
extern void sub_1401ba4e0(void *d, __int64 id, void *name);
extern void sub_140198800(void *s);
extern __int64 *sub_140198380(void);
extern Str *sub_1401981b0(Str *t);
extern void sub_14019c840(void *p);

void sub_140267a90(char *a, int b)
{
    Str s, t;
    Str *x;
    sub_1401eacc0(a, b);
    x = sub_1401ba3b0();
    sub_1401ba4e0(&s, x->id, x->name);
    if (*(unsigned char *)(a + 0x18) & 4) {
        Str *q = (Str *)(a + 0x30);
        if (&s != q)
            sub_1401ba4e0(&s, q->id, q->name);
    } else if (*sub_140198380() == *(__int64 *)(a + 0x30)) {
        x = sub_1401981b0(&t);
        if (&s != x)
            sub_1401ba4e0(&s, x->id, x->name);
        if (s.id == sub_1401ba3b0()->id) {
            sub_14019c840(sub_1401ba3b0());
            return;
        }
    }
    sub_140198800(&s);
}
