typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
typedef struct { int k; char pad[0x14]; } E18;
E18* sub_140344900(E18* first, E18* last, int* v) { for(; first!=last; ++first) if(*v==first->k) break; return first; }
