typedef unsigned __int64 u64;
typedef __int64 i64;
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct D { char pad[0x80]; char *base; } D;
typedef struct C { char pad[0x30]; char *base30; } C;
typedef struct E { char pad[0x20]; D *d; char pad2[0xc]; u8 flag; char pad3[0xb]; C *c; u64 has; D *alt; } E;
#pragma code_seg(push, ".hlp")
static __forceinline i64 df(E *e){ if (!e->flag) return (char*)e - e->c->base30; else { D *d = e->alt; if (!d) d = e->d; return (char*)e - d->base; } }
#pragma code_seg(pop)

#pragma code_seg(push, ".hlp")
static __forceinline int idx(E *e){ return (int)(df(e) / 136); }
#pragma code_seg(pop)

typedef struct F { char pad[0x40]; char *base40; } F;
typedef struct G { char pad[0x10]; F *f; } G;
typedef struct A2 { char pad[8]; char *h; char pad1[8]; i64 b18; int *tab; char pad2[4]; int off2c; } A2;
i64 sub_140af9ad0(A2 *a, i64 n, E *e){ G *g = (G *)e->has; if (g) return a->tab[(int)(((char*)g - g->f->base40) / 40) + *(int *)(a->h + 0x2c)] + n; return a->tab[idx(e)] + n; }
