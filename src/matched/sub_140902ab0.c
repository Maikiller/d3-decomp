extern void* g_141807fb8;

int sub_140902ab0(void *a, void *b, void *c, void *d)
{
    typedef int (*Fn)(void *,void *,void *,void *,void *);
    void *obj = g_141807fb8;
    if (obj) return (*(Fn **)obj)[3](obj,a,b,c,d);
    return 0;
}
