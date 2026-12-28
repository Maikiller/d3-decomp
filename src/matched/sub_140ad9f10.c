#include <string.h>
#include <stdlib.h>
typedef unsigned long long u64; typedef unsigned u32; typedef long long i64; typedef unsigned char u8; typedef unsigned short u16;
struct K{u64 id; int type;}; struct N{N* next; u64 id; int type; int pad; int val;}; struct M{u64 cnt; N** tab; int* find(const K& k);};
#pragma code_seg(".aux")
static __forceinline u64 mix(u64 x){ x^=x>>33; x*=0xff51afd7ed558ccdull; x^=x>>33; x*=0xc4ceb9fe1a85ec53ull; x^=x>>33; return x;} static __forceinline u64 hk(const K& k){ return mix(k.type)+k.id*0xffff; }
#pragma code_seg()
int* M::find(const K& k){ if(tab){ N** p=&tab[hk(k)&(cnt-1)]; for(N* n=*p;n;n=n->next){ if(k.id==n->id && k.type==n->type) break; p=&n->next; } N* r=*p; return r?&r->val:0; } return 0; }