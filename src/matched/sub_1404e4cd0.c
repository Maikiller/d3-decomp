/* 0x1404e4cd0 */
typedef unsigned char u8; typedef unsigned u32; typedef __int64 i64; typedef unsigned __int64 u64;
extern char G; void D(void*,u64); void* f(void**p,u32 fl){*p=&G; if(fl&1) D(p,0x20); return p;}
