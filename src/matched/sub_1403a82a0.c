typedef struct { int v; char p[20]; } E;
E *g_14167d550;
int sub_1403a82a0(const unsigned short *a, const unsigned short *b)
{
    return g_14167d550[*b].v - g_14167d550[*a].v;
}
