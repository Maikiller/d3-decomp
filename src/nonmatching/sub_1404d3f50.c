struct E { __int64 a; int b; int pri; float f; int pad; };
__int64 sub_1404d3f50(int *n, E *a, int *out)
{
    int c = *n, best = 0;
    for (int i = 1; i < c; i++) {
        if (a[i].pri > a[best].pri || (a[i].pri == a[best].pri && a[best].f < a[i].f)) best = i;
    }
    __int64 r = a[best].a;
    *out = a[best].b;
    a[best] = a[*n - 1];
    --*n;
    return r;
}
