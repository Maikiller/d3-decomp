typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
typedef struct{char p[0x498];u64 x;}A;typedef struct{A *a;u64 *b;}S;
void sub_140bb0f10(S *s){s->a->x=*s->b;}
