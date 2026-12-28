typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct N{int a,id; u8 p[0x20]; struct N *next;} N;
N *sub_140c448e0(N *n,int id){ while(n){ n=n->next; if(!n) break; if(n->id==id) return n; } return 0; }
