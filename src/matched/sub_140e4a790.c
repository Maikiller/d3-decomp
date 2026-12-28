typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;typedef long long s64;
char sub_140e4a790(u16 *a, u16 *b){ u16 v=*b; if(a[0]&v) return !(a[1]&v); return 0; }
