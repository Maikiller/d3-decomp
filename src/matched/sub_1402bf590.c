extern void sub_1402c8210(void);
extern int sub_140175420(void (*callback)(void));

struct sub_1402bf550 {
    void *data;
    sub_1402bf550();
    ~sub_1402bf550();
};

struct Entry : sub_1402bf550 {
    int id;
    void (*callback)(void);
    Entry();
};

Entry::Entry()
{
    id = sub_140175420(sub_1402c8210);
    callback = sub_1402c8210;
}
