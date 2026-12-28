typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct N{u64 a; struct N *next; u64 b; void *x; int y;} N;
void sub_140c429b0(N *h,N *n){ N *o=h->next; N *p; h->next=n; do{ p=n; p->x=h->x; p->y=h->y; n=p->next; }while(n); p->next=o; }
