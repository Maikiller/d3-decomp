typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;typedef long long s64;
void sub_140e88a90(char*s){ char c=*s; while(c){ if(c==13){ char*d=s; char*n; c=*s; do{ n=d+1; if(c==13){ *d=10; s++; if(*s==10) s++; } else { c=*s; s++; *d=c; } c=*s; d=n; }while(c); *n=c; return; } s++; c=*s; } }
