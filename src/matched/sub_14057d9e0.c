typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
typedef struct{int n;char p[0x1c];char*k;}S; int sub_14057d9e0(S*s,float t){int i,n=s->n;char*p=s->k; for(i=0;i<n;i++,p+=12) if(!(t>=*(float*)(p+8))) return i-1; return n-1;}
