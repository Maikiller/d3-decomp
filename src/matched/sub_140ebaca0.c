typedef struct { char p[0x18]; char *a; char *b; char *c; } S;
int sub_140ebaca0(S *s)
{
    int n = *(int *)(s->a - 0x10);
    int m = *(int *)(s->b - 0x10);
    int k;
    if (m) n += (n != 0) + m;
    k = *(int *)(s->c - 0x10);
    if (k) return n + (k + (n != 0)) + 1;
    return n + 1;
}
