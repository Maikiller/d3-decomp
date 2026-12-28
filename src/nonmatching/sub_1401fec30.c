struct Object { void *table; Object(); };
extern "C" void sub_14017db00(void *);
extern "C" void sub_1401ff020(void *);

Object::Object()
{
    sub_14017db00(this);
    sub_1401ff020((char *)this + 0x18);
    *(__int64 *)((char *)this + 0x2e8) = 0;
    *(__int64 *)((char *)this + 0x2f0) = 0;
    *(__int64 *)((char *)this + 0x2f8) = 0;
    *(int *)((char *)this + 0x300) = -1;
}
