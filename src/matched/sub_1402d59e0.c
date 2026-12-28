extern void sub_1402d6d10(void);
extern int sub_140175420(void (*callback)(void));

struct sub_1402d59a0 {
    void *data;
    sub_1402d59a0();
    ~sub_1402d59a0();
};

struct Entry : sub_1402d59a0 {
    int id;
    void (*callback)(void);
    Entry();
};

Entry::Entry()
{
    id = sub_140175420(sub_1402d6d10);
    callback = sub_1402d6d10;
}
