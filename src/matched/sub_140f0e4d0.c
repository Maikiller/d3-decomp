struct V { virtual void del(int); };
extern "C" V *g_141872480, *g_1418724a8;
extern "C" void sub_140f0e4d0()
{
    if (g_141872480)
        g_141872480->del(1);
    if (g_1418724a8)
        g_1418724a8->del(1);
}
