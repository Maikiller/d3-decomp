typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
typedef struct{float a,b;int p;int c,d;}S; int sub_140586bf0(S*s,float*d){float a=s->a,b=s->b; if(a>=(b<d[0]?b:d[0]) && a>=b-(d[1]<b?d[1]:b) && s->c!=2) return s->d!=0; return 1;}
