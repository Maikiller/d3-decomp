typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;typedef long long s64;
int sub_140dc8040(u8 *p, int n){ if(n && *(int*)(p+0x28)+n > *(int*)(p+0x24)) return -131; *(int*)(p+0x28)+=n; return 0; }
