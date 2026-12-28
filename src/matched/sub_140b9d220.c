extern "C" char g_141174570;
extern "C" void sub_140b78120(void *);
#pragma code_seg(".aux")
struct Field {
    char state[0x18];
    __forceinline ~Field() noexcept(false) { sub_140b78120(this); }
};
struct Object {
    void *table;
    char prefix[0x8];
    Field first, second, third;
    ~Object() noexcept(false);
};
#pragma code_seg()
Object::~Object() noexcept(false) {
    table = &g_141174570;
}
