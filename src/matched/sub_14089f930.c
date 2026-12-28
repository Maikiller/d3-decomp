struct V { virtual void del(int); };
extern "C" V *g_1417c43a0, *g_1417c43c8;
extern "C" void sub_14089f930()
{
    if (g_1417c43a0)
        g_1417c43a0->del(1);
    if (g_1417c43c8)
        g_1417c43c8->del(1);
}
