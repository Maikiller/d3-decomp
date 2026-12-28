extern void sub_1402c5170(void);
extern int sub_140175420(void (*callback)(void));

struct sub_1402c0250 {
    void *data;
    sub_1402c0250();
    ~sub_1402c0250();
};

struct Entry : sub_1402c0250 {
    int id;
    void (*callback)(void);
    Entry();
};

Entry::Entry()
{
    id = sub_140175420(sub_1402c5170);
    callback = sub_1402c5170;
}
