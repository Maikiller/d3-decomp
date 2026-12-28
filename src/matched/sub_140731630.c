typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
u64 *sub_140189840(void*,void*); void sub_1401756f0(u64,u64);
void sub_140731630(void *a, int fl, u64 *p, void *q, u64 e){
 u64 *r=sub_140189840(q,p); if((u32)(*r>>32)){ if(fl&4) return; sub_1401756f0(*p,e); } *p=0; }
