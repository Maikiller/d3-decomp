typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
typedef struct{int t;int i;float f;}E; typedef struct{char p[0x4c];E e[1];}S; typedef struct{float a,b;}P_; float sub_140587220(S*s,P_*d,u32 i){int t=s->e[i].t; if(t==0x11) return s->e[i].f; return d[t].a;}
