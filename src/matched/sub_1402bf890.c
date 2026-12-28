extern void sub_1402c9a00(void);
extern int sub_140175420(void (*callback)(void));

struct sub_1402bf850 {
    void *data;
    sub_1402bf850();
    ~sub_1402bf850();
};

struct Entry : sub_1402bf850 {
    int id;
    void (*callback)(void);
    Entry();
};

Entry::Entry()
{
    id = sub_140175420(sub_1402c9a00);
    callback = sub_1402c9a00;
}
