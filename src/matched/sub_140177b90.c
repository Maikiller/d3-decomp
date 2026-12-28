typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
typedef struct{char*b;u32 sz;char pad[0x230-12];}E; typedef struct{u32 n;u32 pad;E e[1];}T;
E* sub_140177b90(T*t,char*p){u32 i; for(i=0;i<t->n;i++){ if(p>=t->e[i].b && p<t->e[i].b+t->e[i].sz) return &t->e[i]; } return 0;}
