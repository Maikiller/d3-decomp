extern "C" void sub_140a61b30(void *);
#pragma code_seg(".aux")
struct Field {
    char value[0x20];
    __forceinline ~Field() noexcept(false) { sub_140a61b30(this); }
};
struct Member { Field field; __forceinline ~Member() noexcept(false) {} };
struct Object {
    char prefix[0x20];
    Member first, second;
    ~Object() noexcept(false);
};
#pragma code_seg()
Object::~Object() noexcept(false) {}
