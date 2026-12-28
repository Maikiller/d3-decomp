typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;typedef long long s64;
int sub_140e54400(u8 *p){ int i=*(int*)(p+0x14); if(i==-1) return 0; return *(int*)(*(u8**)p+((s64)i<<6)+0x34); }
