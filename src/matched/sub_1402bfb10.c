extern void sub_1402c8d30(void);
extern int sub_140175420(void (*callback)(void));

struct sub_1402bfad0 {
    void *data;
    sub_1402bfad0();
    ~sub_1402bfad0();
};

struct Entry : sub_1402bfad0 {
    int id;
    void (*callback)(void);
    Entry();
};

Entry::Entry()
{
    id = sub_140175420(sub_1402c8d30);
    callback = sub_1402c8d30;
}
