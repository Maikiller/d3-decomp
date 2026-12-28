typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct E{void *v; u64 k; struct E *next;} E;
typedef struct{E *head; u64 p[3];} B;
typedef struct{B *b; u64 x,y,z; int n;} T;
typedef struct{T *t; int i; E *cur;} It;
void *sub_140c49cb0(It *it){ T *t=it->t;
 if(t->b==0) return 0;
 if(it->cur) it->cur=it->cur->next;
 if(!it->cur){
  int i=it->i;
  for(;i<t->n;i++){ if(t->b[i].head){ it->cur=t->b[i].head; it->i=i+1; break; } }
 }
 if(it->cur) return it->cur->v;
 return 0; }
