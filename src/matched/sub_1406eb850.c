struct sub_140113190 { ~sub_140113190(); };
extern sub_140113190 *g_1416f50b8;
extern "C" void sub_1406eb850(sub_140113190 *p) {
    p->~sub_140113190();
    delete g_1416f50b8;
    g_1416f50b8 = 0;
}
