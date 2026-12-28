typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
typedef struct{u32 w0,k,w2,w3;u8 f;}E;
#pragma code_seg("aux")
static __forceinline bool lt(const E*x,const E*y){if(x->f&&!y->f)return 1;if(y->f&&!x->f)return 0;return x->k<y->k;}
#pragma code_seg()
E *sub_140bb74d0(E *a,E *b,E *c){if(lt(a,b)){if(lt(b,c))return b;else if(lt(a,c))return c;else return a;}
else if(lt(a,c))return a;else if(lt(b,c))return c;else return b;}
