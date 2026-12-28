extern void sub_1402d6cc0(void);
extern int sub_140175420(void (*callback)(void));

struct sub_1402d58a0 {
    void *data;
    sub_1402d58a0();
    ~sub_1402d58a0();
};

struct Entry : sub_1402d58a0 {
    int id;
    void (*callback)(void);
    Entry();
};

Entry::Entry()
{
    id = sub_140175420(sub_1402d6cc0);
    callback = sub_1402d6cc0;
}
