extern void sub_1402cd400(void);
extern int sub_140175420(void (*callback)(void));

struct sub_1402bffd0 {
    void *data;
    sub_1402bffd0();
    ~sub_1402bffd0();
};

struct Entry : sub_1402bffd0 {
    int id;
    void (*callback)(void);
    Entry();
};

Entry::Entry()
{
    id = sub_140175420(sub_1402cd400);
    callback = sub_1402cd400;
}
