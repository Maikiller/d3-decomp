struct I { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void set(int); };
extern "C" int sub_14019cd20(void *);
extern "C" void *sub_1401ba5a0(void *, void *, const char *);
extern "C" I *sub_140197d90(void *);
extern "C" void sub_1403fb7e0(void *, float);
extern "C" void sub_1403fbdb0(void *name) {
    if (sub_14019cd20(name)) {
        char buf[0x210];
        sub_140197d90(sub_1401ba5a0(buf, name, ".selected"))->set(0);
        sub_1403fb7e0(name, 1.0f);
    }
}
