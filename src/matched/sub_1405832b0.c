typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
typedef struct{int n;char p[0x4c];int i,prev,f;}S; void sub_1405832b0(S*s){int i=s->i; if(s->f){s->prev=i; i++; s->i=i; if(i<s->n) goto z;} else if(i!=-1) goto z; s->i=0; s->f=0; return; z: s->f=0;}
