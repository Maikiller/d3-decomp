typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;typedef long long s64;
char sub_140e88620(u8 *a,u8 *b){ while(*a==*b){ if(!*a) return 1; a++; b++; } return 0; }
