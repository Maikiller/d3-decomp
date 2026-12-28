typedef struct { char p[8]; unsigned v; } S;
extern unsigned g_141704d2c;
int sub_1407009b0(const S *a, const S *b)
{
    return ((a->v + g_141704d2c) & 0xffffff) - ((b->v + g_141704d2c) & 0xffffff);
}
