extern "C" { extern char g_1416c91f8[]; extern char g_14105dfb8[]; void sub_140fb9e50(); int sub_140c71174(void (*)()); }
inline void *operator new(unsigned __int64, void *p) { return p; }
struct sub_1403786a0 { sub_1403786a0(); ~sub_1403786a0(); };
struct Object : sub_1403786a0 {
    Object() { *(void **)this = g_14105dfb8; }
};
extern "C" void sub_140049530() {
    ((Object *)g_1416c91f8)->Object::Object();
    sub_140c71174(sub_140fb9e50);
}
