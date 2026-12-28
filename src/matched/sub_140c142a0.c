typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
typedef struct { u64 k; int d; } E; typedef struct { char a[0x128]; E* p; u32 n; } S; typedef struct { u64 off; u64 len; } R;
u8 sub_140c142a0(S* s, R* r, u8 f){ u64 b=r->off; u64 end=b+r->len; int depth=0; E* it=s->p; E* last=it+s->n;
 for(;it!=last;++it){ if(it->k > b){ if(depth>0){ if(!f) return 0; } else { if(f) return 0; } return it->k>=end; } depth+=it->d; }
 return f^1; }
