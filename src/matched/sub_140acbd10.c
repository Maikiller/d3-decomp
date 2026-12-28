struct V { virtual void del(int); };
extern "C" V *g_14180ae08, *g_14180ae00;
extern "C" void sub_140acbd10()
{
    if (g_14180ae08)
        g_14180ae08->del(1);
    if (g_14180ae00)
        g_14180ae00->del(1);
}
