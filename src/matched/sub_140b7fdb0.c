extern "C" char g_141170c58[], g_141170c40[];
extern "C" void sub_140b7fdb0(void **p)
{
    *p = g_141170c58;
    try {
        if (p[3]) ((void (*)(void *))p[3])(p[4]);
    } catch (...) {
        *p = g_141170c40;
        throw;
    }
    *p = g_141170c40;
}
