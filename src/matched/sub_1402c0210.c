extern void sub_1402cad40(void);
extern int sub_140175420(void (*callback)(void));

struct sub_1402c01d0 {
    void *data;
    sub_1402c01d0();
    ~sub_1402c01d0();
};

struct Entry : sub_1402c01d0 {
    int id;
    void (*callback)(void);
    Entry();
};

Entry::Entry()
{
    id = sub_140175420(sub_1402cad40);
    callback = sub_1402cad40;
}
