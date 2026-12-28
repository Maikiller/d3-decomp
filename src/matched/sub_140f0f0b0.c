struct V { virtual void del(int); };
extern "C" V *g_1418724c0, *g_1418724e8;
extern "C" void sub_140f0f0b0()
{
    if (g_1418724c0)
        g_1418724c0->del(1);
    if (g_1418724e8)
        g_1418724e8->del(1);
}
