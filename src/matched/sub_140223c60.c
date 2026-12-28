struct Base { Base(); ~Base(); };
extern "C" Base *sub_1403bf6d0(Base *);
extern "C" char g_140fee0f8;
inline Base::Base() { sub_1403bf6d0(this); }
struct sub_140223c60 : Base { sub_140223c60(); };
sub_140223c60::sub_140223c60() {
    *(void **)this = &g_140fee0f8;
    *(int *)((char *)this + 0xae8) = -1;
}
