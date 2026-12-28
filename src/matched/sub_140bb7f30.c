typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
struct E{u64 h;u8 f;char p[0x37];u32 k;u64 q;};
#pragma code_seg("aux")
static __forceinline bool lt(const E*x,const E*y){if(x->f&&!y->f)return true;if(y->f&&!x->f)return false;if(x->k<y->k)return true;if(x->k>y->k)return false;return x->q<y->q;}
#pragma code_seg()
void sub_140bb7f30(E *first,i64 top,i64 hole,E *v){while(hole>top){i64 i=(hole-1)>>1;if(!lt(first+i,v))break;first[hole]=first[i];hole=i;}first[hole]=*v;}
