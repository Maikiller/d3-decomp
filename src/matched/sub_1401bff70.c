extern "C" char g_140fe6110;
extern "C" void sub_14017db80(void *);
#pragma code_seg(".aux")
struct Field {
    char state[0x20];
    __forceinline ~Field() noexcept(false) { sub_14017db80(this); }
};
struct Object {
    void *table;
    char prefix[0x10];
    Field first, second;
    ~Object() noexcept(false);
};
#pragma code_seg()
Object::~Object() noexcept(false) {
    table = &g_140fe6110;
}
