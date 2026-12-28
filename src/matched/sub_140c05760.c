typedef unsigned char u8; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
typedef struct { u64 off; u32 len; } A; typedef struct { u64 a; u32 sz; } B;
u8 sub_140c05760(A* a, B* b, u32* out){ *out=0; if(a->off <= b->sz){ u32 n=a->len; *out=n; if(n==0xffffffff){ n=b->sz-(u32)a->off; *out=n; } return a->off + n <= b->sz; } return 0; }
