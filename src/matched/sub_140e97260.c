typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;typedef long long s64;
int sub_140e97260(const u8*a,const u8*b){ u8 x,y; do{ u8 c=*a++; u8 d=*b++; x=(u8)(c-0x61)<=0x19?c-0x20:c; y=(u8)(d-0x61)<=0x19?d-0x20:d; if(x!=y) return 0; }while(x); return 1; }
