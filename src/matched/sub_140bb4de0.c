typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
typedef struct{char p[0x10];u64 a;u32 b;}A;typedef struct{A *a;char f;}S;
void sub_140bb4de0(S *s){if(s->f){s->a->a=0;s->a->b=0;}}
