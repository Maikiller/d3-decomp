extern void sub_1402d0490(void);
extern int sub_140175420(void (*callback)(void));

struct sub_1402ce110 {
    void *data;
    sub_1402ce110();
    ~sub_1402ce110();
};

struct Entry : sub_1402ce110 {
    int id;
    void (*callback)(void);
    Entry();
};

Entry::Entry()
{
    id = sub_140175420(sub_1402d0490);
    callback = sub_1402d0490;
}
