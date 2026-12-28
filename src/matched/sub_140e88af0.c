typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;typedef long long s64;
void sub_140e88af0(char*s){ char*d=s; char*r=s; unsigned char c=*s; while(c){ if(c<=32 && (c==10||c==13||c==32)){ if(d!=s && d[-1]!=32) *d++=32; } else { *d++=*r; } c=*++r; } if(d!=s && d[-1]==32) d--; *d=0; }
