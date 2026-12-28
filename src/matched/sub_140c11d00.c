typedef unsigned char u8; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
typedef struct { u64 off; u64 len; } A; typedef struct { u64 a; u64 sz; } B;
u8 sub_140c11d00(A* a, B* b, u64* out){ *out=0; if(a->off <= b->sz){ u64 n=a->len; *out=n; if(n==(u64)-1){ n=b->sz-a->off; *out=n; } return a->off + n <= b->sz; } return 0; }
