typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef __int64 i64; typedef unsigned __int64 u64;
extern "C" void sub_14077d420(void*,void*,int*);
__forceinline void k(void* p,void* q,int v){ sub_14077d420(p,q,&v);} extern "C" void sub_14077bb10(void* p,void* q,int v){ k(p,q,v); }