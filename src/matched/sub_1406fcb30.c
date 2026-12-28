typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#define VF(o,off) ((*(void***)(o))[(off)/8])
typedef struct E { void *p0; void *ty; char rest[0xb0]; } E;
extern void sub_140189640(E *, void *, int);
extern void *sub_1408c70f0(int);
extern void *sub_140700120(void *);
struct V { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void m(int, char *, E *, void *); };
void f(char *o, char *r)
{
    void *t = sub_1408c70f0(F(int, o, 0x50));
    E tmp;
    void *x;
    sub_140189640(&tmp, t, 0);
    x = sub_140700120(o);
    ((V *)t)->m(F(int, r, 8), r, &tmp, x);
}
