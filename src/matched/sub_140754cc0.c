typedef struct { char pad[0x10c]; int base; int a[7]; int b[7]; } S;
int sub_140754cc0(const S *s, int i, int j)
{
    int v = s->base;
    if (i != -1)
        v *= s->a[i];
    else if (j != 0)
        v *= s->b[j];
    return v;
}
