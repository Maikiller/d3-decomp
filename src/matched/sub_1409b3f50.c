struct V { virtual void del(int); };
extern "C" V *g_1418096c0, *g_1418096e8;
extern "C" void sub_1409b3f50()
{
    if (g_1418096c0)
        g_1418096c0->del(1);
    if (g_1418096e8)
        g_1418096e8->del(1);
}
