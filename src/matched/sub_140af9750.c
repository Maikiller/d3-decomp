typedef unsigned __int64 u64;
typedef __int64 i64;
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct D { char pad[0x80]; char *base; } D;
typedef struct C { char pad[0x30]; char *base30; } C;
typedef struct E { char pad[0x20]; D *d; char pad2[0xc]; u8 flag; char pad3[0xb]; C *c; u64 has; D *alt; } E;
#pragma code_seg(push, ".hlp")
static __forceinline int idx(E *e){ if (!e->flag) return (int)(((char*)e - e->c->base30) / 136); else { D *d = e->alt; if (!d) d = e->d; return (int)(((char*)e - d->base) / 136); } }
#pragma code_seg(pop)

typedef struct A { char pad[0x10]; i64 b10, b18; int *tab; } A;
i64 sub_140af9750(A *a, E *e){ int *t = a->tab; if (e->has) return t[idx(e)] + a->b18; return t[idx(e)] + a->b10; }
