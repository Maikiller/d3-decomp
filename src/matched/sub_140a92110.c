typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { u64 a; void (*f)(void*, void*); u64 b; char d[1]; } S;
void sub_140a92110(S *s, void *x){ s->f(x, s->d); }
