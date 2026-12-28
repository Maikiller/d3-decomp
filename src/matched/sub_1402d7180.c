extern void sub_1402dd9d0(void);
extern int sub_140175420(void (*callback)(void));

struct sub_1402d7140 {
    void *data;
    sub_1402d7140();
    ~sub_1402d7140();
};

struct Entry : sub_1402d7140 {
    int id;
    void (*callback)(void);
    Entry();
};

Entry::Entry()
{
    id = sub_140175420(sub_1402dd9d0);
    callback = sub_1402dd9d0;
}
