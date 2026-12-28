struct R { char b[0x210]; R(__int64 id, const char *n); };
struct D { __int64 id; char name[8]; };
extern D *sub_1401ba3b0(void);
extern int sub_1401ec070(void *a, void *c);
extern int sub_1401eb340(void *a, void *c);
struct S { char pad[0x18]; unsigned char f18; char pad1[0x17]; __int64 q30; char n38[0xa0c]; int fa44;
    R get(void *c); };

R S::get(void *c)
{
    if ((f18 & 4) && fa44 && sub_1401ec070(this, c) && sub_1401eb340(this, c))
        return R(q30, n38);
    D *x = sub_1401ba3b0();
    return R(x->id, x->name);
}
