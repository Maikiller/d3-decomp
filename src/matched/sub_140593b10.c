typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
typedef struct N{u64 x;struct N*prev,*next;}N; typedef struct{N*head,*tail;}L; void sub_140593b10(L*l,N**pn){N*n=*pn; if(n->next){ if(n->prev) n->prev->next=n->next; else l->head=n->next; n->next->prev=n->prev; l->tail->next=n; n->prev=l->tail; n->next=0; l->tail=n;}}
