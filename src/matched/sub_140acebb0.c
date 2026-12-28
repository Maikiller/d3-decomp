struct V { virtual void del(int); };
extern "C" V *g_14180ae80, *g_14180ae78;
extern "C" void sub_140acebb0()
{
    if (g_14180ae80)
        g_14180ae80->del(1);
    if (g_14180ae78)
        g_14180ae78->del(1);
}
