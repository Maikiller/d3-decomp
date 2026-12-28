typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
typedef struct { int a,b; } K; typedef struct N N; struct N { int a,b; char p[0x198]; N* next; };
N* sub_1403a4f10(char* p, K* k) { N* n=*(N**)(p+0x468); while(n){ N* c=n; n=n->next; if(c->a==k->a && c->b==k->b) return c; } return 0; }
