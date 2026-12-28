extern "C" {
extern char g_140fd2430;
}
struct sub_14017db80 {
    char data[0x18];
    ~sub_14017db80();
};
struct Object {
    void *table;
    char prefix[0x470];
    sub_14017db80 fields[0x2];
    ~Object();
};
Object::~Object() {
    table = &g_140fd2430;
}
