extern void sub_1402c7e10(void);
extern int sub_140175420(void (*callback)(void));

struct sub_1402c00d0 {
    void *data;
    sub_1402c00d0();
    ~sub_1402c00d0();
};

struct Entry : sub_1402c00d0 {
    int id;
    void (*callback)(void);
    Entry();
};

Entry::Entry()
{
    id = sub_140175420(sub_1402c7e10);
    callback = sub_1402c7e10;
}
