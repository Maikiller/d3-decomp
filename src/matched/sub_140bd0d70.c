extern char g_14117aee0[];
extern "C" void sub_140113190(void *), sub_140bc7a60(void *), sub_140b78120(void *);
struct First { char data[0x18]; ~First() { sub_140b78120(this); } };
struct Second { char data[0x20]; ~Second() { sub_140bc7a60(this); } };
struct Third { ~Third() { sub_140113190(this); } };
struct Object {
    char * table;
    char header[0x18];
    First a;
    Second b;
    Third c;
    ~Object() { table = g_14117aee0; }
};
extern "C" void sub_140bd0d70(Object *p) { p->~Object(); }
