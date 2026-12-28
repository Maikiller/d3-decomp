typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
typedef struct{u32 w0,k,w2,w3;u8 f;}E;
#pragma code_seg("aux")
static __forceinline bool lt(const E*x,const E*y){if(x->f&&!y->f)return 1;if(y->f&&!x->f)return 0;return x->k<y->k;}
#pragma code_seg()
void sub_140bb70d0(E *first,E *last){E *i;for(i=first+1;i!=last;++i){E v=*i;E *j=i;while(j!=first&&lt(&v,j-1)){*j=j[-1];--j;}*j=v;}}
