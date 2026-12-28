struct Object { void *table; Object(); };
extern "C" void sub_1401e4490(void *);
extern "C" void sub_1401f0010(void *);
extern "C" char g_140fe9dd8;

Object::Object()
{
    sub_1401e4490(this);
    table = &g_140fe9dd8;
    *(__int64 *)((char *)this + 0x4b8) = -1;
    *(__int64 *)((char *)this + 0x4c0) = -1;
    sub_1401f0010(this);
}
