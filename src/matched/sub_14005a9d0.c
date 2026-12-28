extern "C" { extern char g_141704d30[]; void sub_140fbb240(); int sub_140c71174(void (*)()); }
inline void *operator new(unsigned __int64, void *p) { return p; }
struct sub_14026d2a0 { sub_14026d2a0(int, int); ~sub_14026d2a0(); };
struct Object : sub_14026d2a0 {
    Object() : sub_14026d2a0(0x10, 0) { *(int *)((char *)this + 0x78) = 1; }
};
extern "C" void sub_14005a9d0() {
    ((Object *)g_141704d30)->Object::Object();
    sub_140c71174(sub_140fbb240);
}
