extern void *(*imp_140fc2270)(void *);
void **sub_14010eee0(void **o, void *a)
{
    *o = imp_140fc2270(a);
    return o;
}
