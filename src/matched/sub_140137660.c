typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned char u8;
u8 f(char**h){ char*a=*h; if(a){ char*b=*(char**)(a+0x50); if(b) return *(u64*)(b+8)!=0; } return 0; }
