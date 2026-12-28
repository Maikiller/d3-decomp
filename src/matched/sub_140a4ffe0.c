struct V { virtual void del(int); };
extern "C" V *g_14180a138, *g_14180a130;
extern "C" void sub_140a4ffe0()
{
    if (g_14180a138)
        g_14180a138->del(1);
    if (g_14180a130)
        g_14180a130->del(1);
}
