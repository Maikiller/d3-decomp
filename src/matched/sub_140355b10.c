typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
typedef struct T T; typedef struct { void (*d)(T*,u32); } V; struct T { V* vt; char pad[0xe8]; };
void sub_140355b10(T* first, T* last) { for(; first!=last; ++first) first->vt->d(first,0); }
