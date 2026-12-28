extern char g_140fe6110;
extern void sub_14017db80(void *) throw();
struct String {
    char data[0x20];
    ~String() { sub_14017db80(this); }
};
struct Tag {
    void *table;
    char data[0x10];
    String first, second;
    ~Tag() { table = &g_140fe6110; }
};
struct Owner {
    char data[0x18];
    struct Short {
        char data[0x18];
        ~Short() { sub_14017db80(this); }
    } name;
    Tag tag;
    ~Owner();
};
Owner::~Owner() {}
