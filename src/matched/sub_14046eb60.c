extern "C" char g_1415c4490;
extern "C" char *g_1416c5cc0;
extern "C" int sub_14019cd20(void *);
extern "C" void *sub_140197cc0(void *);
extern "C" void sub_140268860(void *, int);
extern "C" void sub_140268fd0(void *, int, int, int);
extern "C" void sub_14046f5a0(void *);
extern "C" void sub_14046eb60()
{
    if (sub_14019cd20(&g_1415c4490) && g_1416c5cc0) {
        void *o = sub_140197cc0(&g_1415c4490);
        int e = *(int *)(g_1416c5cc0 + 0x60);
        if (e == -1) {
            sub_140268860(o, 0);
        } else {
            sub_140268fd0(o, e, 0, 0);
            if (*(int *)(g_1416c5cc0 + 0x64))
                sub_14046f5a0(g_1416c5cc0);
        }
    }
}
