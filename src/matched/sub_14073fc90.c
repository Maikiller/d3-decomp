typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct{int v; int w; int p[2];} E; struct S{char p[0x134c]; E e[1];};
int sub_14073fc90(struct S* s,int i,int* o){ int v=s->e[i].v; if(v!=-1 && o) *o=s->e[i].w; return v; }
