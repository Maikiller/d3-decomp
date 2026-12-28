typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;typedef long long i64;
typedef struct N{u64 a;struct N*n;}N;N* sub_140c2cb00(N* p){ N* r=p; if(!p) return 0; for(p=p->n;p;p=p->n) r=p; return r; }
