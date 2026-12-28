typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
typedef struct{u64 k;u64 p[3];}E;typedef struct{int *b;E *e;int *next;}M;
int sub_140bbdb80(M *m,u64 *key,u32 h){u32 i;if(!m->b)return -1;for(i=m->b[h];i!=0xffffffff;i=m->next[i])if(m->e[i].k==*key)break;return i;}
