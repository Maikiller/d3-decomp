typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
typedef struct { u32* bk; u64* keys; u32* nx; char p[8]; u32 cap; } Tb;
typedef struct { u32 idx; u32* link; } It;
static __forceinline u64 mix(u64 k){ k^=k>>33; k*=0xff51afd7ed558ccdULL; k^=k>>33; k*=0xc4ceb9fe1a85ec53ULL; return k; }
It* sub_140be8450(Tb* t, It* r, u64* key){
  u64 k=*key; u64 h=mix(k);
  u32* p=&t->bk[((h>>33)^(u32)h)&(t->cap-1)];
  u32 i=*p;
  while(i!=0xffffffff){ if(t->keys[i]==k) break; p=&t->nx[i]; i=*p; }
  r->idx=i; r->link=p; return r; }
