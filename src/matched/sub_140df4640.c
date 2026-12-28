#pragma code_seg(".aux")
extern "C" void sub_140eef410(void *), sub_14092f430(void *);
struct Base { __forceinline ~Base() noexcept(false) { sub_14092f430(this); } };
struct Part { __forceinline ~Part() noexcept(false) { sub_140eef410(this); } };
struct Object : Base {
    char fields[0x28];
    Part member;
    ~Object() noexcept(false);
};
#pragma code_seg()
Object::~Object() noexcept(false) {
    char *p = (char *)this;
    void (**fn)(void *,int,int) = (void (**)(void *,int,int))*(void * *)(p + 0x58);
    void (*invoke)(void *,int,int) = *fn;
    invoke(p + 0x60,0,0);
} // sub_140df4640
