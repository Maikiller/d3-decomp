struct V { virtual void del(int); };
extern "C" V *g_1417c4360, *g_1417c4388;
extern "C" void sub_14089f070()
{
    if (g_1417c4360)
        g_1417c4360->del(1);
    if (g_1417c4388)
        g_1417c4388->del(1);
}
