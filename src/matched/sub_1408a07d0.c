typedef unsigned __int64 u64; typedef unsigned int u32; typedef unsigned char u8;
typedef struct { char p[32]; } E; typedef struct { u32 n; E* d; } V;
E* sub_1408a07d0(V*a,u32*b){ u32 i=b[1]; if(i<a->n) return a->d+i; return 0; }
