extern "C" { extern char g_1414971a0[]; void sub_140fb98d0(); int sub_140c71174(void (*)()); }
inline void *operator new(unsigned __int64, void *p) { return p; }
struct sub_1401848b0 { sub_1401848b0(int, int); ~sub_1401848b0(); };
struct Object : sub_1401848b0 {
    Object() : sub_1401848b0(0x10, 0) { *(int *)((char *)this + 0x78) = 1; }
};
extern "C" void sub_1400464c0() {
    ((Object *)g_1414971a0)->Object::Object();
    sub_140c71174(sub_140fb98d0);
}
