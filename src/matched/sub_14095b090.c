struct V { virtual void del(int); };
extern "C" V *g_141808780, *g_1418087a8;
extern "C" void sub_14095b090()
{
    if (g_141808780)
        g_141808780->del(1);
    if (g_1418087a8)
        g_1418087a8->del(1);
}
