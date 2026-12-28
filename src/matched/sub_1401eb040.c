extern "C" void sub_1401f0010(void *);
struct Base { Base(); ~Base(); virtual void v(); };
struct A : Base { virtual void v(); A(); };
A::A()
{
    *(long long *)((char *)this + 0x4b8) = 0xffffffffffffffff;
    *(long long *)((char *)this + 0x4c0) = 0xffffffffffffffff;
    sub_1401f0010(this);
}
