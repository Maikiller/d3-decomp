extern "C" unsigned char g_14120aaf0[];
extern "C" unsigned g_14120a4f0[];
struct C { char d[0x1d8]; int (*fn)(void *); void *arg; };
extern "C" int sub_140e973e0(C *c)
{
    int u = c->fn(c->arg);
    if (u & 0xffff0000) return 0;
    return g_14120a4f0[g_14120aaf0[(__int64)u >> 8] * 8 + ((u >> 5) & 7)] & (1 << (u & 0x1f));
}
