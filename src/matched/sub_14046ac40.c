extern "C" char g_1415c9500;
extern "C" char *g_1416c5cb8;
extern "C" int sub_14019cd20(void *);
extern "C" void *sub_140197cc0(void *);
extern "C" void sub_140268860(void *, int);
extern "C" void sub_140268fd0(void *, int, int, int);
extern "C" void sub_14046bc00(void *);
extern "C" void sub_14046ac40()
{
    if (sub_14019cd20(&g_1415c9500) && g_1416c5cb8) {
        void *o = sub_140197cc0(&g_1415c9500);
        int e = *(int *)(g_1416c5cb8 + 0x68);
        if (e == -1) {
            sub_140268860(o, 0);
        } else {
            sub_140268fd0(o, e, 0, 0);
            if (*(int *)(g_1416c5cb8 + 0x6c))
                sub_14046bc00(g_1416c5cb8);
        }
    }
}
