typedef struct { char pad[0x244]; unsigned int a; unsigned int b; } G;
extern G *g_141470d80;

float sub_14018e670(void)
{
    G *g = g_141470d80;
    if (g->b == 0)
        return 4.0f / 3.0f;
    return (float)g->a / (float)g->b;
}
