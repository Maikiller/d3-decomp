typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
typedef struct N { char p[0x20]; struct N *next,*prev; char q[0x208]; void *own; } N;
typedef struct { char p[0x210]; N *n; } S;
typedef struct { char p[0x30]; void *id; char q[0x438]; S *a; u64 n; char r[8]; N *head,*tail; } O;
void sub_1401ead20(O *o){ N *last=0; u32 i; o->head=0; for(i=0;i<o->n;i++){ N *x=o->a[i].n; if(x && x->own==o->id){ if(!o->head){ o->head=x; last=0; } else last->next=x; x->prev=last; last=x; } } if(last) last->next=0; o->tail=last; }
