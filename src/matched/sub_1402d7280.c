extern void sub_1402dc7a0(void);
extern int sub_140175420(void (*callback)(void));

struct sub_1402d7240 {
    void *data;
    sub_1402d7240();
    ~sub_1402d7240();
};

struct Entry : sub_1402d7240 {
    int id;
    void (*callback)(void);
    Entry();
};

Entry::Entry()
{
    id = sub_140175420(sub_1402dc7a0);
    callback = sub_1402dc7a0;
}
