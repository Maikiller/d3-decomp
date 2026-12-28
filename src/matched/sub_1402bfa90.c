extern void sub_1402c8040(void);
extern int sub_140175420(void (*callback)(void));

struct sub_1402bfa50 {
    void *data;
    sub_1402bfa50();
    ~sub_1402bfa50();
};

struct Entry : sub_1402bfa50 {
    int id;
    void (*callback)(void);
    Entry();
};

Entry::Entry()
{
    id = sub_140175420(sub_1402c8040);
    callback = sub_1402c8040;
}
