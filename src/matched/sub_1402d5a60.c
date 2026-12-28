extern void sub_1402d6c60(void);
extern int sub_140175420(void (*callback)(void));

struct sub_1402d5a20 {
    void *data;
    sub_1402d5a20();
    ~sub_1402d5a20();
};

struct Entry : sub_1402d5a20 {
    int id;
    void (*callback)(void);
    Entry();
};

Entry::Entry()
{
    id = sub_140175420(sub_1402d6c60);
    callback = sub_1402d6c60;
}
