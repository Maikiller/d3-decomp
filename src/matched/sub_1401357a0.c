typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned char u8;
char* f(char*s){ if(*(u64*)(s+0x20)>0xf) return *(char**)(s+8); return s+8; }
