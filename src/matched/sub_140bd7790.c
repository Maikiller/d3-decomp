typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
typedef struct L{struct L *next,*prev;}L;
void sub_140bd7790(L *h,char *o){L *n=(L*)(o+8);n->prev->next=n->next;n->next->prev=n->prev;n->prev=h->prev;n->next=h;h->prev=n;n->prev->next=n;}
