extern void sub_1402c75b0(void);
extern int sub_140175420(void (*callback)(void));

struct sub_1402bfd50 {
    void *data;
    sub_1402bfd50();
    ~sub_1402bfd50();
};

struct Entry : sub_1402bfd50 {
    int id;
    void (*callback)(void);
    Entry();
};

Entry::Entry()
{
    id = sub_140175420(sub_1402c75b0);
    callback = sub_1402c75b0;
}
