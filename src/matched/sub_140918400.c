extern "C" {
    extern char g_141124768, g_140fce128, g_141125298, g_140fea350;
    void sub_1409072c0();
    void *sub_140175460(unsigned __int64);
    void *sub_140175c00(unsigned __int64, int, const char *, int);
    bool sub_140113ef0(void *);
}
struct Payload {
    void *object;
    struct { __int64 a, b; } args;
};
struct Control {
    void *table;
    int strong, weak;
    void *function, *methods;
    Payload *data;
    void *state;

    void *operator new(unsigned __int64 bytes) { return sub_140175460(bytes); }
    void operator delete(void *);
    __forceinline Control(Payload *src) : strong(1), weak(1) {
        table = &g_141124768;
        if (sub_140113ef0(src)) {
            function = nullptr;
            methods = &g_140fce128;
        } else {
            function = (void *)sub_1409072c0;
            methods = &g_141125298;
            Payload *copy = (Payload *)sub_140175c00(0x18, 8, &g_140fea350, 0x3b);
            copy->object = src->object;
            copy->args = src->args;
            data = copy;
        }
    }
};
struct Shared {
    void *ptr;
    Control *control;
    Shared(Control *block) : ptr(&block->function), control(block) {}
    ~Shared();
};

extern "C" Shared sub_140918400(Payload *src) {
    return Shared(new Control(src));
}
