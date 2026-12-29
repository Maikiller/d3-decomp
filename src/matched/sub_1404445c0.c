extern "C" char *g_1416c5c30;
extern "C" char g_141563bc0[];
extern "C" int sub_14019cd20(void *);
struct W { virtual void v0(); };
extern "C" void **sub_140197f00(void *);
extern "C" void sub_1404445c0(void) {
    if (g_1416c5c30 && *(int *)(g_1416c5c30 + 0x20) != -1 && sub_14019cd20(g_141563bc0)) {
        void **o = sub_140197f00(g_141563bc0);
        (*(void (**)(void *, int))((char *)*o + 0x130))(o, *(int *)(g_1416c5c30 + 0x20));
    }
}
