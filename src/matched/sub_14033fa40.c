struct I { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void set(int); };
extern "C" int sub_14019cd20(void *);
extern "C" I *sub_1401983c0(void *);
extern "C" void *sub_140197fe0(void *);
extern "C" void sub_1401e8b80(void *, int, float), sub_1401e8dd0(void *);
extern "C" char g_141540070[], g_1415406a0[];
extern "C" void sub_14033fa40(int v) {
    if (sub_14019cd20(g_141540070) && sub_14019cd20(g_1415406a0)) {
        sub_1401983c0(g_141540070)->set(v);
        void *p = sub_140197fe0(g_1415406a0);
        if (v) sub_1401e8b80(p, 0, 0.0f);
        else sub_1401e8dd0(p);
    }
}
