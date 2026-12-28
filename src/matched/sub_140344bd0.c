typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
typedef struct { u64 a,b,c; } T;
T* sub_140344bd0(T* first, T* last, T* d) { for(; first!=last; ++first, ++d){ T t=*first; *first=*d; *d=t; } return d; }
