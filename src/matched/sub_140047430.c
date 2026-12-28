extern "C" { extern char g_14167c0c0[]; extern char g_14104d5b8[]; void sub_140fb9b80(); int sub_140c71174(void (*)()); }
inline void *operator new(unsigned __int64, void *p) { return p; }
struct sub_1403a0b10 { sub_1403a0b10(); ~sub_1403a0b10(); };
struct Object : sub_1403a0b10 {
    Object() { *(void **)this = g_14104d5b8; }
};
extern "C" void sub_140047430() {
    ((Object *)g_14167c0c0)->Object::Object();
    sub_140c71174(sub_140fb9b80);
}
