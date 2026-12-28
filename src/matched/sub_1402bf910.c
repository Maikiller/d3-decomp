extern void sub_1402c7490(void);
extern int sub_140175420(void (*callback)(void));

struct sub_1402bf8d0 {
    void *data;
    sub_1402bf8d0();
    ~sub_1402bf8d0();
};

struct Entry : sub_1402bf8d0 {
    int id;
    void (*callback)(void);
    Entry();
};

Entry::Entry()
{
    id = sub_140175420(sub_1402c7490);
    callback = sub_1402c7490;
}
