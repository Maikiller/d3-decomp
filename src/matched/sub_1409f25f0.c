extern char g_1411421f8[];
struct Base { ~Base(); };
struct Object : Base {
    void *table;
    char data[0xf0 - 8];
    void *value;
    ~Object();
};
extern void sub_1404badf0(void *);
inline Object::~Object() {
        table = g_1411421f8;
        if (value) sub_1404badf0(value);
}
extern void sub_1409f1630(void *);
inline Base::~Base() { sub_1409f1630(this); }
extern "C" void sub_1409f25f0(Object *p) { p->~Object(); }
