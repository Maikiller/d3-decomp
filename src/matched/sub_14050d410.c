extern "C" void sub_14050dd00(void *);
struct Base { Base(); ~Base(); virtual void v(); };
struct A : Base { virtual void v(); A(); };
A::A()
{
    *(long long *)((char *)this + 0xa08) = 0xffffffffffffffff;
    *(long long *)((char *)this + 0xa10) = 0xffffffffffffffff;
    sub_14050dd00(this);
}
