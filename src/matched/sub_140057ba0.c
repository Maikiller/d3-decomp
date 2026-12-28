extern "C" { extern char g_1416f02d8[]; extern char g_14106c630[]; void sub_140fba850(); int sub_140c71174(void (*)()); }
inline void *operator new(unsigned __int64, void *p) { return p; }
struct sub_1403786a0 { sub_1403786a0(); ~sub_1403786a0(); };
struct Object : sub_1403786a0 {
    Object() { *(void **)this = g_14106c630; }
};
extern "C" void sub_140057ba0() {
    ((Object *)g_1416f02d8)->Object::Object();
    sub_140c71174(sub_140fba850);
}
