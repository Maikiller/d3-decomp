int sub_140189ca0(void *, int *, int);
int sub_140189ea0(void *a, int *out)
{
    int v;
    int r = sub_140189ca0(a, &v, 1);
    if (!r) { *out = v != 0; return 0; }
    return r;
}
