extern void **device;
typedef void (*Method)(void *, void *, int, void *);
void sub_140190790(void **p, int n, void *arg)
{
    (*(Method **)device)[40](device, *p, n, p);
}
