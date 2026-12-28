typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
typedef u64 (*F1)(u64,u64,char*); typedef u64 (*F2)(char,u64*);
u64 sub_140574750(char*o,u64 a,u64*c){char*s=*(char**)(o+0x60); F1 fn=*(F1*)(s+0x4a0); if(fn) return fn(a,(u64)c,s+0x4b0); return (*(F2*)c)(1,c+2);}
