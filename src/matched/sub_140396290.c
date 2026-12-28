typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
typedef struct { u64 a; int k; char p[0x94]; } E;
int sub_140396290(char* p) { u32 n=(u32)(*(u32*)(p+0x50)/(u64)160); E* e=*(E**)(p+0x58); int r=n; s64 i; for(i=0;i<(int)n;i++){ int k=e[i].k; r = k==-1 ? r : r+k; } return r; }
