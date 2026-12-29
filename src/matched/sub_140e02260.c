extern "C" void sub_14095a2d0(void *);
struct Base { __forceinline ~Base() noexcept(false) { sub_14095a2d0(this); } };
struct Ref { virtual ~Ref(); int count; };
struct sub_140e02260 : Base {
    char storage[0x30];
    Ref *ref;
    ~sub_140e02260() noexcept(false);
};
sub_140e02260::~sub_140e02260() noexcept(false) {
    Ref *value = ref;
    if (value && !--value->count)
        (*(void (**)(Ref *, int))*(void **)value)(value, 1);
}
