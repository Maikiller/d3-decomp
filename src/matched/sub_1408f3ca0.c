/* 0x1408f3ca0 */
typedef unsigned char u8; typedef unsigned u32; typedef __int64 i64; typedef unsigned __int64 u64;
void F(void*); void f(char*p,int v){*(int*)(p+0x18)=v; *(u64*)(*(char**)(p+8)+0x410)=*(u64*)(p+0x28); (*(char**)(*(char**)(p+8)+8))[*(u64*)(p+0x28)]=0; F(p+0x20);}
