extern void sub_1402cd230(void);
extern int sub_140175420(void (*callback)(void));

struct sub_1402c0050 {
    void *data;
    sub_1402c0050();
    ~sub_1402c0050();
};

struct Entry : sub_1402c0050 {
    int id;
    void (*callback)(void);
    Entry();
};

Entry::Entry()
{
    id = sub_140175420(sub_1402cd230);
    callback = sub_1402cd230;
}
