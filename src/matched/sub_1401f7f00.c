struct Object { void *table; Object(); };
extern "C" void sub_1401eaff0(void *);
extern "C" void sub_14017db00(void *);
extern "C" void sub_1401fd160(void *);
extern "C" char g_140fea0a8;

Object::Object()
{
    sub_1401eaff0(this);
    table = &g_140fea0a8;
    sub_14017db00((char *)this + 0xa50);
    sub_14017db00((char *)this + 0xa80);
    sub_1401fd160(this);
}
