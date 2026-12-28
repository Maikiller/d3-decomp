extern void sub_1402c9c40(void);
extern int sub_140175420(void (*callback)(void));

struct sub_1402bf6d0 {
    void *data;
    sub_1402bf6d0();
    ~sub_1402bf6d0();
};

struct Entry : sub_1402bf6d0 {
    int id;
    void (*callback)(void);
    Entry();
};

Entry::Entry()
{
    id = sub_140175420(sub_1402c9c40);
    callback = sub_1402c9c40;
}
