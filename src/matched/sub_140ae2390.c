/* 0x140ae2390 */
typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
int strcmp(const char*,const char*);
#pragma intrinsic(strcmp)
typedef struct N{struct N*next;const char*key;void*val;}N; typedef struct{u64 n;N**b;}M;
void*sub_140ae2390(M*m,const char**k){ if(m->b){ const char*s=*k; N**pp; N*n; u64 h=0; { const char*p=s; char c; for(c=*p;c;c=*++p) h=h*5+c; } pp=&m->b[h&(m->n-1)]; n=*pp; while(n){ if(!strcmp(s,n->key)) break; pp=&n->next; n=*pp; } if(*pp) return (*pp)->val; } return 0; }
