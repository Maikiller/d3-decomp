extern "C" { extern char g_1417088c0[]; void sub_140fbb380(); int sub_140c71174(void (*)()); }
inline void *operator new(unsigned __int64, void *p) { return p; }
struct sub_14026b860 { sub_14026b860(int, int); ~sub_14026b860(); };
struct Object : sub_14026b860 {
    Object() : sub_14026b860(0x10, 0) { *(int *)((char *)this + 0x78) = 1; }
};
extern "C" void sub_14005dab0() {
    ((Object *)g_1417088c0)->Object::Object();
    sub_140c71174(sub_140fbb380);
}
