typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define PP(p,o) (*(char**)((char*)(p)+(o)))
typedef struct N{struct N*a,*next;}N; void g(void*); void f(char*s){N*p=*(N**)(s+8); if(p){do{N*n=p->next; g(p); p=n;}while(p); *(N**)(s+8)=p;}}
