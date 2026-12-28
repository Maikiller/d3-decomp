extern void *sub_14017dce0(void *);
__declspec(dllimport) char imp_fn(void *);
int sub_1406f91c0(void *a, void *b, void *o, char *out)
{
    *out = imp_fn(sub_14017dce0(o));
    return 1;
}
