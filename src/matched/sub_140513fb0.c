struct Base { Base(); ~Base(); };
extern "C" Base *sub_1401e4400(Base *);
extern "C" char g_14105da28;
inline Base::Base() { sub_1401e4400(this); }
struct sub_140513fb0 : Base { sub_140513fb0(); };
sub_140513fb0::sub_140513fb0() {
    *(void **)this = &g_14105da28;
    *(int *)((char *)this + 0x4a8) = -1;
}
