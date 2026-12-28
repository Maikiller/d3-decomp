typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned char u8;
u8 f(char*p){ if(p){ char*a=*(char**)(p+0x50); if(a){ char*b=*(char**)(a+8); if(b) return *(u64*)(b+0x40)==0; } } return 1; }
