typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
typedef struct L { struct L* n; struct L* p; } L;
static __forceinline void u(L* l){ l->p->n=l->n; l->n->p=l->p; l->p=l; l->n=l; }
void sub_140c0f020(char* a){ u((L*)(a+64)); }
