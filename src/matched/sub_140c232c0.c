typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct L{struct L *next,*prev;} L;
void sub_140c232c0(L *h,L *n){ n->prev=h->prev; n->next=h; h->prev->next=n; h->prev=n; }
