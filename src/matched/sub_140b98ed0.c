extern void *g_1414124c0;
extern void (*g_1414124b8)(void*, void*, int, int, unsigned char, void*, int);
struct Handle {
    void *value;
    ~Handle() {
        if (value) g_1414124b8(g_1414124c0, value, 0, 0, 0, 0, 0);
    }
};
struct sub_140b98ed0 {
    Handle*p;
    ~sub_140b98ed0();
};
sub_140b98ed0::~sub_140b98ed0() {
    p->~Handle();
}
