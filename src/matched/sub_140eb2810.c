typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;typedef long long s64;
int sub_140eb2810(u16 *a,u16 *b){ while(*b){ if(!*a || *a!=*b) return 0; a++; b++; } return 1; }
