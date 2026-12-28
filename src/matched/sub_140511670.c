void sub_14019c710(void *p);
void sub_1401923b0(void *p);
extern void *vt_14105d4d8[];
struct Base { ~Base(); };
struct A : Base { char pad[0xa60 - 1]; void *p60; int f68; ~A(); };
A::~A()
{
    *(void **)this = vt_14105d4d8;
    if (*(int *)((char *)this + 0xa68) && *(void **)((char *)this + 0xa60)) {
        sub_14019c710((char *)this + 0xa70);
        sub_1401923b0((char *)this + 0xa60);
    }
}
