typedef unsigned __int64 u64;
typedef __int64 i64;
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct D { char pad[0x80]; char *base; } D;
typedef struct C { char pad[0x30]; char *base30; } C;
typedef struct E { char pad[0x20]; D *d; char pad2[0xc]; u8 flag; char pad3[0xb]; C *c; u64 has; D *alt; } E;
#pragma code_seg(push, ".hlp")
static __forceinline int idx(E *e){ D *d; if (!e->flag) return (int)(((char*)e - e->c->base30) / 136); d = e->alt; if (d) return (int)(((char*)e - d->base) / 136); return (int)(((char*)e - e->d->base) / 136); }
#pragma code_seg(pop)

typedef struct W { char pad[0x28]; int off; } W;
void sub_140afb440(W *a, char *base, E *e){ u32 k = ~(1u << (idx(e) % 32)); u32 *bm = (u32 *)(a->off + base); bm[idx(e) / 32] &= k; }
