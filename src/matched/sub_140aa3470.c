struct V { virtual void del(int); };
extern "C" V *g_14180a318, *g_14180a310;
extern "C" void sub_140aa3470()
{
    if (g_14180a318)
        g_14180a318->del(1);
    if (g_14180a310)
        g_14180a310->del(1);
}
