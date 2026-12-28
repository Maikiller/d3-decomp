extern "C" void sub_1405013a0(void *);
struct Base { Base(); ~Base(); virtual void v(); };
struct A : Base { virtual void v(); A(); };
A::A()
{
    *(long long *)((char *)this + 0xa0c) = 0xffffffffffffffff;
    *(long long *)((char *)this + 0xa14) = 0xffffffffffffffff;
    sub_1405013a0(this);
}
