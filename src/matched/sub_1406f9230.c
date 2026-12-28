extern void *sub_14017dce0(void *);
__declspec(dllimport) int imp_fn(void *);
int sub_1406f9230(void *a, void *b, void *o, int *out)
{
    *out = imp_fn(sub_14017dce0(o));
    return 1;
}
