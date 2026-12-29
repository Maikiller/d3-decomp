extern "C" void (*g_140fc1048)(void *, int, void *, int *, int);
extern "C" void (*g_140fc1030)(void *);
extern "C" void (*g_140fc1068)(void *, int);
struct H { void *a; void *h; };
void sub_140c709d0(void *buf, H *p)
{
    int n = 0;
    g_140fc1048(p->h, 2, 0, &n, 0);
    if (n == 0x10)
        g_140fc1048(p->h, 2, buf, &n, 0);
    if (p->h)
        g_140fc1030(p->h);
    if (p->a)
        g_140fc1068(p->a, 0);
}
