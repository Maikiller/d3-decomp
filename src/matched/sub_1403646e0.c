typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
typedef struct N N; struct N { u64 a; int id; char pad[0x3c]; N* next; };
N* sub_1403646e0(char* p, int id) { N* n=*(N**)(p+0x10); while(n){ N* c=n; n=n->next; if(c->id==id) return c; } return 0; }
