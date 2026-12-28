typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
typedef struct{u32 a,b;}E;
#pragma code_seg("aux")
static __forceinline bool lt(const E*x,const E*y){return x->a<y->a||(x->a==y->a&&x->b<y->b);}
#pragma code_seg()
E *sub_140ba32f0(E *a,E *b,E *c){if(lt(a,b)){if(lt(b,c))return b;else if(lt(a,c))return c;else return a;}
else if(lt(a,c))return a;else if(lt(b,c))return c;else return b;}
