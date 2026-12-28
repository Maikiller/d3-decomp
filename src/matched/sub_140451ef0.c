typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define P(o,t) (*(t*)((char*)p+(o)))
#define K(x) (**(u64**)((x)+8))
char*sub_140451ef0(char*a,char*b,char*c){u64 x=K(a),y=K(b),z=K(c);
 if(x<y){ if(y<z) return b; else if(x<z) return c; else return a; } else if(x<z) return a; else if(y<z) return c; else return b;}
