extern "C" void sub_140b7f9f0(void *, void *);
struct sub_140b780f0 {
    ~sub_140b780f0();
};
sub_140b780f0::~sub_140b780f0()
{
    if (((char *)this)[0x10])
        sub_140b7f9f0(**(char ***)(char *)this + 0x928, **(void ***)((char *)this + 0x8));
}
