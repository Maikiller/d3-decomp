typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct N{u8 p[0x10]; struct N *next,*prev;} N;
typedef struct{u64 a; N *head,*tail;} L;
void sub_140c34550(L *l,N *n){ if(n->prev) n->prev->next=n->next; else l->head=n->next;
 if(n->next) n->next->prev=n->prev; else l->tail=n->prev; n->next=0; n->prev=0; }
