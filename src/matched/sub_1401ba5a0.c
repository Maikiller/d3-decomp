struct Str { void *d[4]; Str(); ~Str(); const char *fmt(const char *f, ...); };
struct S { char d[8]; void init(const char *); };
struct A { char pad[8]; char name[1]; };
extern const char s_1ba5a0[];
S *sub_1401ba5a0(S *out, A *a, void *b)
{
    out->init(Str().fmt(s_1ba5a0, a->name, b));
    return out;
}
