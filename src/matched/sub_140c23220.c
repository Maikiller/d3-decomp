extern void (*g_140fc13b0)(void *);

void **sub_140c23220(void **p, void *q)
{
    *p = q;
    g_140fc13b0(q);
    return p;
}
