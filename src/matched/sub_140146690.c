struct sub_140146650 { sub_140146650(); ~sub_140146650(); };
extern "C" char g_140fcc038;
struct Obj : sub_140146650 {
    Obj();
};
Obj::Obj() {
    *(void **)this = &g_140fcc038;
    *(int *)((char *)this + 0x20) = 0;
    *(void **)((char *)this + 0x28) = 0;
}
