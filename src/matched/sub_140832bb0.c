typedef struct { int v; char p[0x54]; } S;
extern char *g;
int sub_140832bb0(int n)
{
    int s1 = 0;
    __int64 i;
    for (i = 2; i >= n; --i)
        s1 += ((S *)(g + 0x260))[i].v + ((S *)(g + 0xd0))[i].v;
    return s1;
}
