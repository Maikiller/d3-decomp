extern void sub_1402ccfd0(void);
extern int sub_140175420(void (*callback)(void));

struct sub_1402c0150 {
    void *data;
    sub_1402c0150();
    ~sub_1402c0150();
};

struct Entry : sub_1402c0150 {
    int id;
    void (*callback)(void);
    Entry();
};

Entry::Entry()
{
    id = sub_140175420(sub_1402ccfd0);
    callback = sub_1402ccfd0;
}
