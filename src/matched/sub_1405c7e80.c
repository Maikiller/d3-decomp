typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned char u8;
void sub_1405c7e80(char*c){ u32 i; for(i=0;(u64)i<*(u64*)(c+0x40);i++) *(int*)(*(char**)(c+0x38)+(u64)i*0x32f0+0x32e8)=0; }
int sub_1405c7e80_b(char*c,char*p){ u64 n=*(u64*)(c+0x28); u32 i=0; if(n){ char*b=*(char**)(c+0x20); u64 k=*(u64*)(p+0x168); do{ if(*(u64*)(b+(u64)i*0x228+0x168)==k) return i; i++; }while((u64)i<n); } return -1; }
