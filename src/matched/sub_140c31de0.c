typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct N{u8 p[0x10]; struct N *next,*prev;} N;
typedef struct{u64 a; N *head,*tail;} L;
void sub_140c31de0(L *l,N *n){ n->next=0; if(l->head){ N *t=l->tail; t->next=n; n->prev=t; l->tail=n; } else { n->prev=0; l->head=n; l->tail=n; } }
