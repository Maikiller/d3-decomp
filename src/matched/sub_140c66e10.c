struct Tab { char p0[0x80]; void (*close)(void *); int (*open)(const wchar_t *, void **); };
extern "C" Tab *g_14181dc30;
extern "C" bool sub_140c66e10()
{
    void *h;
    int r = g_14181dc30->open(L"WDigest", &h);
    if (!r)
        g_14181dc30->close(h);
    return r == 0;
}
