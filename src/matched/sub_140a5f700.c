typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { void (*f)(char*, void*); int off; } M;
void *sub_140a5f700(void *r, M *m, char **o){ m->f(*o + m->off, r); return r; }
