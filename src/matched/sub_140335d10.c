struct I { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void set(int); };
extern "C" int sub_14019cd20(void *);
extern "C" I *sub_140197d90(void *);
extern "C" int sub_1402f7270();
extern "C" char g_1415ce150[], g_1415cedb0[];
extern "C" char *g_14166f070;
extern "C" void sub_140335d10() {
    char *g = g_14166f070;
    if (g) {
        int v = *(int *)(g + 0x10);
        if (v && sub_1402f7270()) v = 0;
        if (sub_14019cd20(g_1415ce150)) sub_140197d90(g_1415ce150)->set(v);
        if (sub_14019cd20(g_1415cedb0)) sub_140197d90(g_1415cedb0)->set(v);
    }
}
