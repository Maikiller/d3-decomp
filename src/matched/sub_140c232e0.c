typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct L{struct L *next,*prev;} L;
void sub_140c232e0(L *n){ n->next->prev=n->prev; n->prev->next=n->next; n->next=n; n->prev=n; }
