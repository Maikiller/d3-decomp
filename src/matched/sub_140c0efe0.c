typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
typedef struct L { struct L* n; struct L* p; } L;
#pragma code_seg(".aux")
static __forceinline void un(L* l){ l->p->n=l->n; l->n->p=l->p; }
static __forceinline void ins(L* l, L* pos){ l->p=pos->p; l->n=pos; pos->p=l; l->p->n=l; }
#pragma code_seg()
void sub_140c0efe0(L** it, char* o){ L* l=(L*)(o+0x40); L* pos=*it; un(l); ins(l,pos); }
