typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
typedef struct L{struct L*n,*p;}L;
#define INS(h,x) {(x)->p=(h)->p; (x)->n=(h); (h)->p=(x); (x)->p->n=(x);}
void sub_140179dc0(char*o,char*x){ L*h,*e; P(x,0x48)=o; h=(L*)(o+0x60); e=(L*)(x+0x50); INS(h,e); }
