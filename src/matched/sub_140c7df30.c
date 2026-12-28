// sub_140c7df30 (168 bytes) EXACT flags: /O2 /TP /GS- /Zc:inline
typedef unsigned u32; typedef unsigned long long u64; typedef unsigned char u8; typedef long long i64; typedef unsigned short u16;
#pragma pack(push,4)
struct W { double xy; u32 z; };
#pragma pack(pop)
struct E { W a; W p; W b; W q; W c; char r[0x70-60]; }; struct S { char p0[0x10fd8]; E e[8]; }; struct T { E e[0x26e+8]; };
int f(S *s, int i, W *o1, W *o2, W *o3, W *o4){ if((u32)i<=7){ if(o1) *o1 = s->e[i].a; if(o2) *o2 = s->e[i].b; if(o3) *o3 = ((T*)s)->e[i+0x26e].a; if(o4) *o4 = s->e[i].c; return 0; } return 0x1f; }
