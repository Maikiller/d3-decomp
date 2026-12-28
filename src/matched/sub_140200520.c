struct R { char b[0x210]; R(__int64 id, const char *n); };
struct D { __int64 id; char name[8]; };
struct Str { __int64 id; char name[0x208]; };
struct Obj { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
    virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void get(Str *s, void *c); };
extern D *sub_1401ba3b0(void);
extern int sub_1401ec070(void *a, void *c);
struct S { char pad[0x30]; __int64 q30; char n38[0xe50]; Obj *e88; R get(void *c); };

R S::get(void *c)
{
    Str s;
    if (e88) {
        e88->get(&s, c);
        if (s.id != sub_1401ba3b0()->id)
            return R(s.id, s.name);
        if (sub_1401ec070(this, c))
            return R(q30, n38);
    }
    D *x = sub_1401ba3b0();
    return R(x->id, x->name);
}
