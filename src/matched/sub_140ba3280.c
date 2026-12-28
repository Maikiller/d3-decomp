typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
typedef struct{u32 a,b;}E;
#pragma code_seg("aux")
static __forceinline bool lt(const E*x,const E*y){return x->a<y->a||(x->a==y->a&&x->b<y->b);}
#pragma code_seg()
void sub_140ba3280(E *first,E *last){E *i;for(i=first+1;i!=last;++i){E v=*i;E *j=i;while(j!=first&&lt(&v,j-1)){*j=j[-1];--j;}*j=v;}}
