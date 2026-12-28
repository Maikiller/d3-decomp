typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct N { struct N *n, *p; } N;
void sub_140b78ac0(N *pos, char *e)
{
    N *x = (N*)(e+0x40);
    x->p->n = x->n;
    x->n->p = x->p;
    x->p = pos->p;
    x->n = pos;
    pos->p = x;
    x->p->n = x;
}
