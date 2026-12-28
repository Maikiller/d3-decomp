void sub_140525c70(int **s, int i, int j)
{
    int *d = *s;
    int *b = d + j;
    int *a = d + i;
    int t = d[i];
    *a = *b;
    *b = t;
}
