typedef struct { char pad[0x18]; char *base; unsigned n; } S;
char *sub_140180dd0(S *p)
{
    return p->base + ((unsigned __int64)p->n << 5);
}
