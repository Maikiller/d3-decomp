extern "C" { extern char g_14162e630[], g_1415e6f68[]; extern unsigned __int64 g_1415e6f60; extern int g_1413eea0c, g_1413eea08;
int sub_14019cd20(void *); void *sub_1401983c0(void *); void sub_1401ba4e0(void *, unsigned __int64, void *); void sub_1402635f0(); int sub_140701fe0(int); void sub_140263180(); }
static inline void call48(void *o, int v) { (*(void (**)(void *, int))(*(char **)o + 0x48))(o, v); }
extern "C" void sub_140262ba0()
{
    if (sub_14019cd20(g_14162e630))
        call48(sub_1401983c0(g_14162e630), 0);
    sub_1401ba4e0(g_14162e630, g_1415e6f60, g_1415e6f68);
    call48(sub_1401983c0(g_14162e630), 1);
    sub_1402635f0();
    g_1413eea0c = sub_140701fe0(0x781);
    g_1413eea08 = sub_140701fe0(0x333);
    sub_140263180();
}
