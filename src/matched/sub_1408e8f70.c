extern char g_14111cb68;
extern "C" void sub_14056ae80(void *);
extern "C" void sub_140af6cf0(void *);
extern "C" void sub_140af5fe0(void *);
struct Base { ~Base() { sub_140af5fe0(this); } void *table; };
struct Header { ~Header() { sub_140af6cf0(this); } char data[0x10]; };
struct Item { ~Item() { sub_14056ae80(this); } char data[0x18]; };
struct Object : Base {
    Header header;
    Item a, b, c, d;
    ~Object() { table = &g_14111cb68; }
};
extern "C" void sub_1408e8f70(Object *p) {
    p->~Object();
}
