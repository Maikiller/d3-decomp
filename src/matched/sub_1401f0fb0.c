extern void sub_1401f1400(void *p);
extern "C" void sub_140175be0(void *p);
struct B { char d[0x20]; ~B(); };
struct C { char pad[8]; B b; void *p28; char pad2[8]; __int64 n38; ~C() noexcept(false); };
C::~C() noexcept(false)
{
    sub_1401f1400(this);
    if (n38 >= 0) { sub_140175be0(p28); p28 = 0; }
}
