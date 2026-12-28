struct Object { void *table; Object(); };
extern "C" void sub_1401e4550(void *);
extern "C" char g_140fe90c8;

Object::Object()
{
    sub_1401e4550(this);
    table = &g_140fe90c8;
    *(__int64 *)((char *)this + 0x470) = 0;
    *(__int64 *)((char *)this + 0x478) = 0;
    *(__int64 *)((char *)this + 0x480) = 0;
    *(__int64 *)((char *)this + 0x488) = 0;
    *(__int64 *)((char *)this + 0x490) = 0;
}
