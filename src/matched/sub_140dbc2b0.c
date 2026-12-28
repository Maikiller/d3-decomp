typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;typedef long long s64;
long long sub_140dbc2b0(u8 *p, s64 v){ if(v>=0){ s64 q=v>>*(int*)(p+0x3c); s64 r=v-(q<<*(int*)(p+0x3c)); int x; if(p[0]>3 || (p[0]==3 && (p[1]>2 || (p[1]==2 && p[2]>=1)))) x=1; else x=0; return q+(r-x); } return -1; }
