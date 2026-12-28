struct Base {
    Base();
    ~Base();
};
extern "C" void sub_140229b30(Base *);
extern "C" void sub_1405115b0(Base *);
extern "C" char g_14105d368;
inline Base::Base() { sub_140229b30(this); }
struct sub_140510d50 : Base { sub_140510d50(); };
sub_140510d50::sub_140510d50()
{
    *(void **)this = &g_14105d368;
    *(int *)((char *)this + 0xb58) = 0;
    sub_1405115b0(this);
}
