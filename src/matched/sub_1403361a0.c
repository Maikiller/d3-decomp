struct I { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void set(int); };
extern "C" int sub_14019cd20(void *);
extern "C" I *sub_140197d90(void *);
extern "C" int sub_1402f72b0();
extern "C" char g_1415ce780[], g_1415cf3e0[];
extern "C" char *g_14166f070;
extern "C" void sub_1403361a0() {
    char *g = g_14166f070;
    if (g) {
        int v = *(int *)(g + 0x18);
        if (v && sub_1402f72b0()) v = 0;
        if (sub_14019cd20(g_1415ce780)) sub_140197d90(g_1415ce780)->set(v);
        if (sub_14019cd20(g_1415cf3e0)) sub_140197d90(g_1415cf3e0)->set(v);
    }
}
