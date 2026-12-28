typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
typedef struct { int* d; u64 b; int n; } A;
int sub_140372ce0(char* p) { A* a=*(A**)(p+0x58); if(!a->n) return -1; return *a->d; }
