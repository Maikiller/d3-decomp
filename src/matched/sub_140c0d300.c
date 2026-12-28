typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
typedef struct { u32 a; u32 k; } E;
void sub_140c0d300(E** first, E** last){ E** i; for(i=first+1;i!=last;++i){ E* v=*i; E** h=i; while(h!=first && v->k > h[-1]->k){ *h=h[-1]; --h; } *h=v; } }
