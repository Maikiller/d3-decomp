extern "C" char g_14120dd08;
void sub_140175470(void *, int);
typedef void (*Callback)(void *, int, int);
struct Base {
    ~Base() { *(void *volatile *)this = &g_14120dd08; }
};
struct Object : Base {
    ~Object() noexcept(false) {
        Callback *table = *(Callback **)((char *)this + 0x10);
        Callback fn = *table;
        fn((char *)this + 0x18, 0, 0);
    }
};
extern "C" Object *sub_140edb390(Object *p, unsigned flags)
{
    p->~Object();
    if (flags & 1) sub_140175470(p, 0x28);
    return p;
}
