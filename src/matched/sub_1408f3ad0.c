extern "C" void sub_140175be0(void *), sub_140120340(void *);
extern char g_14111df48[], g_14111de90[], g_140fc8c30[];
struct Base {
    void *volatile table;
    char state[0x18];
    ~Base() {
        table = g_140fc8c30;
    }
};
struct Field {
    ~Field() {
        sub_140120340(this);
    }
};
struct sub_1408f3ad0 : Base {
    Field field;
    ~sub_1408f3ad0();
};
sub_1408f3ad0::~sub_1408f3ad0() {
    table = g_14111df48;
    table = g_14111de90;
    if (*(__int64 *)((char *)this + 0x40) >= 0) sub_140175be0(*(void **)((char *)this + 0x30));
}
