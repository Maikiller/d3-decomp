struct Str { ~Str(); char d[0x18]; };
struct S { virtual void v0(); virtual void v1(); virtual void v2(); virtual Str v3(); };
char *sub_14017dce0(void *);
char *sub_140ebdd30(char *);
void sub_14017dbf0(void *, char *);
extern "C" void sub_1407319f0(S *s, void *b, void *c, void *out)
{
    sub_14017dbf0(out, sub_140ebdd30(sub_14017dce0(&s->v3())));
}
