typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
typedef struct { u32 k; char r[92]; } K; typedef struct { u32* bk; K* keys; u32* nx; } T_;
u32 sub_140c09930(T_* t, u32* k, u32 h){ u32 i; if(!t->bk) return 0xffffffff; i=t->bk[h]; while(i!=0xffffffff){ if(t->keys[i].k==*k) break; i=t->nx[i]; } return i; }
