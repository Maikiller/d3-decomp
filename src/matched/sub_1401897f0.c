extern void sub_140175470(void *);
struct B { void *q; ~B(); };
struct A { void *p; B b; ~A(); };
A::~A()
{
    sub_140175470(p);
    p = 0;
}
