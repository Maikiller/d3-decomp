struct R { char b[0x210]; R(__int64 id, const char *n); };
struct D { __int64 id; char name[8]; };
struct P { char pad[0x20]; __int64 q20; };
extern D *sub_1401ba3b0(void);
extern int sub_1401ec070(void *a, void *c);
extern int sub_1401eb340(void *a, void *c);
extern "C" unsigned __int64 strlen(const char *);
#pragma intrinsic(strlen)
struct S {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual const char *v32();
    char pad[0x10]; unsigned char f18; char pad1[0x17]; __int64 q30; char n38[0x500]; P *p538;
    R get(void *c, int *d);
};

R S::get(void *c, int *d)
{
    if ((f18 & 4) && sub_1401ec070(this, c) && sub_1401eb340(this, c)) {
        const char *s;
        if ((p538 && p538->q20) || ((s = v32()) != 0 && (int)strlen(s)))
            return R(q30, n38);
        *d = 0;
    }
    D *x = sub_1401ba3b0();
    return R(x->id, x->name);
}
