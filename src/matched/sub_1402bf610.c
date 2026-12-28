extern void sub_1402cc1f0(void);
extern int sub_140175420(void (*callback)(void));

struct sub_1402bf5d0 {
    void *data;
    sub_1402bf5d0();
    ~sub_1402bf5d0();
};

struct Entry : sub_1402bf5d0 {
    int id;
    void (*callback)(void);
    Entry();
};

Entry::Entry()
{
    id = sub_140175420(sub_1402cc1f0);
    callback = sub_1402cc1f0;
}
