extern char g_14121e7f0[];
typedef struct { void *a; char *s; } S;
char *sub_14010e540(S *s)
{
    return s->s ? s->s : g_14121e7f0;
}
