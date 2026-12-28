typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
typedef struct L { struct L* n; struct L* p; } L;
static __forceinline void mv(L* l, L* pos){ l->p->n=l->n; l->n->p=l->p; l->p=pos->p; l->n=pos; pos->p=l; l->p->n=l; }
void sub_140bffb50(char* a, char* b){ mv((L*)(a+16),(L*)(b+16)); }
