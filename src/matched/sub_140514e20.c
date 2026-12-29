extern "C" void *memset(void *, int, unsigned __int64);
struct sub_1401f7f00 { sub_1401f7f00(); ~sub_1401f7f00(); };
extern "C" char g_14105de48;
struct Obj : sub_1401f7f00 {
    Obj();
};
Obj::Obj() {
    *(void **)this = &g_14105de48;
    memset((char *)this + 0xaa0, 0, 8);
}
