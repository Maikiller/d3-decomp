typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
typedef struct { char a[0x10ac]; int st; } S;
void sub_140bf9c20(S* s, int n){ int c=s->st; if(c==9||n==9) s->st=9; else if(c==7||n==7) s->st=7; else if(c==0||c==15) s->st=n; }
