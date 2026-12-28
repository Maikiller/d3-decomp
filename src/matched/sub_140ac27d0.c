struct V { virtual void del(int); };
extern "C" V *g_14180ad78, *g_14180ada0;
extern "C" void sub_140ac27d0()
{
    if (g_14180ad78)
        g_14180ad78->del(1);
    if (g_14180ada0)
        g_14180ada0->del(1);
}
