struct R { char b[0x210]; R(__int64 id, const char *n); };
struct D { __int64 id; char name[8]; };
struct Str { __int64 id; char name[0x208]; };
extern D *sub_1401ba3b0(void);
extern int sub_1401ec070(void *a, void *c);
extern void sub_1401ea790(void *a, Str *s);
struct S { char pad[0x18]; unsigned char f18; char pad1[0x17]; __int64 q30; char n38[8]; R get(void *c); };

R S::get(void *c)
{
    if (!(f18 & 4)) {
        D *x = sub_1401ba3b0();
        return R(x->id, x->name);
    }
    Str s;
    sub_1401ea790(this, &s);
    if (s.id == sub_1401ba3b0()->id && sub_1401ec070(this, c))
        return R(q30, n38);
    return R(s.id, s.name);
}
