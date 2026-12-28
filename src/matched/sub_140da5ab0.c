int sub_140da5ab0(int *a, int *b)
{
    int x = a[0], w = a[1], y = b[0];
    if (w + x >= y && b[1] + y >= x) return 1;
    return 0;
}
