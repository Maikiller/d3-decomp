extern void sub_1402c64c0(void);
extern int sub_140175420(void (*callback)(void));

struct sub_1402bf750 {
    void *data;
    sub_1402bf750();
    ~sub_1402bf750();
};

struct Entry : sub_1402bf750 {
    int id;
    void (*callback)(void);
    Entry();
};

Entry::Entry()
{
    id = sub_140175420(sub_1402c64c0);
    callback = sub_1402c64c0;
}
