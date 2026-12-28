typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;typedef long long s64;
char sub_140e4c560(u8 *a, u8 *b){ int x=*(int*)(a+4); if(x==*(int*)(b+4) && x) return x>0; if((*(u16*)b & *(u16*)(a+2)) && (*(u16*)(b+2) & *(u16*)a)) return 1; return 0; }
