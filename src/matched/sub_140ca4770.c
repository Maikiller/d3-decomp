int sub_140ca4770(void *p, char *q, int *out)
{
    typedef int (*Fn)(void *,void *,int,int *);
    int *v = (int *)(q+0x28);
    int result = (*(Fn **)p)[6](p,*(void * *)((char *)q + 0x20),*(int *)((char *)q + 0xc),v);
    *out = *v;
    return result;
}
