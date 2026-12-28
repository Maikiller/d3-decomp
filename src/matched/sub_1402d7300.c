extern void sub_1402ddce0(void);
extern int sub_140175420(void (*callback)(void));

struct sub_1402d72c0 {
    void *data;
    sub_1402d72c0();
    ~sub_1402d72c0();
};

struct Entry : sub_1402d72c0 {
    int id;
    void (*callback)(void);
    Entry();
};

Entry::Entry()
{
    id = sub_140175420(sub_1402ddce0);
    callback = sub_1402ddce0;
}
