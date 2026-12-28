/* 0x14057b7b0 */
typedef unsigned char u8; typedef unsigned u32; typedef __int64 i64; typedef unsigned __int64 u64;
void* G(void*); extern char A,B; void* f(void**p){*p=G(p); *(void**)*p=&A; ((void**)*p)[1]=&B; return p;}
