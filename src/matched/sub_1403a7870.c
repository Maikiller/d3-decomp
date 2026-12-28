typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
int sub_1403a7870(char* p) { int v=*(int*)(p+0x28); if(p[0]&1) return v/3; return v-2; }
