struct O { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual const char *v32(); };
struct P { char pad[0x20]; void (*fn)(void *); };
extern "C" unsigned __int64 strlen(const char *);
#pragma intrinsic(strlen)
extern char byte_14166ee98[];
extern void sub_140297c40(void *a, void *b, const char *s, int n, int c, int d);

void sub_140268bb0(O *a)
{
    char *b = (char *)a;
    const char *s = a->v32();
    P *p = *(P **)(b + 0x538);
    int n;
    if (p && p->fn) {
        p->fn(b + 0x30);
        return;
    }
    if (s && (int)strlen(s)) {
        sub_140297c40(byte_14166ee98, b + 0x30, s, *(int *)(b + 0x5c0), 0, 1);
    } else {
        O *o = *(O **)(b + 0xa80);
        if (o && o->v32() && (int)strlen((*(O **)(b + 0xa80))->v32()))
            sub_140297c40(byte_14166ee98, b + 0x30, (*(O **)(b + 0xa80))->v32(), *(int *)(b + 0x5c0), 0, 1);
    }
}
