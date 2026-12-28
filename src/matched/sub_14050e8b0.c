extern "C" void sub_14050ecc0(void *);
struct Base { Base(); ~Base(); virtual void v(); };
struct A : Base { virtual void v(); A(); };
A::A()
{
    *(long long *)((char *)this + 0xda0) = 0xffffffffffffffff;
    *(long long *)((char *)this + 0xda8) = 0xffffffffffffffff;
    sub_14050ecc0(this);
}
