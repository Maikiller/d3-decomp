extern "C" void sub_14017db80(void *);
#pragma code_seg(".aux")
struct Field {
    char value[0x18];
    __forceinline ~Field() noexcept(false) { sub_14017db80(this); }
};
struct Member { char prefix[0x8]; Field first, second; ~Member() noexcept(false) {} };
struct Object {
    char prefix[0x8];
    Member first;
    ~Object() noexcept(false);
};
#pragma code_seg()
Object::~Object() noexcept(false) {}
