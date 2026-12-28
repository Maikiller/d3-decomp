extern "C" void sub_14017db80(void *);
#pragma code_seg(".aux")
struct Field {
    char value[0x20];
    __forceinline ~Field() noexcept(false) { sub_14017db80(this); }
};
struct Member { Field field; __forceinline ~Member() noexcept(false) {} };
struct Object {
    char prefix[0x18];
    Member first, second;
    ~Object() noexcept(false);
};
#pragma code_seg()
Object::~Object() noexcept(false) {}
