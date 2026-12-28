struct V { virtual void del(int); };
extern "C" V *g_14180a340, *g_14180a338;
extern "C" void sub_140aa4a60()
{
    if (g_14180a340)
        g_14180a340->del(1);
    if (g_14180a338)
        g_14180a338->del(1);
}
