struct Object { void *table; Object(); };
extern "C" void sub_1401e4400(void *);
extern "C" void sub_1401e94d0(void *);
extern "C" char g_140fe8eb0;

Object::Object()
{
    sub_1401e4400(this);
    table = &g_140fe8eb0;
    sub_1401e94d0(this);
}
