extern void sub_1402c8500(void);
extern int sub_140175420(void (*callback)(void));

struct sub_1402bf450 {
    void *data;
    sub_1402bf450();
    ~sub_1402bf450();
};

struct Entry : sub_1402bf450 {
    int id;
    void (*callback)(void);
    Entry();
};

Entry::Entry()
{
    id = sub_140175420(sub_1402c8500);
    callback = sub_1402c8500;
}
