/* 0x140e2cff0 */
typedef unsigned char u8; typedef unsigned u32; typedef __int64 i64; typedef unsigned __int64 u64;
void F(void*); void f(char*p,int v){*(int*)(p+0x41c)=v; (*(char**)(p+0x430))[*(u64*)(p+0x10)]=0; F(p+0x420);}
