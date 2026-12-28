extern void sub_1402dd480(void);
extern int sub_140175420(void (*callback)(void));

struct sub_1402d71c0 {
    void *data;
    sub_1402d71c0();
    ~sub_1402d71c0();
};

struct Entry : sub_1402d71c0 {
    int id;
    void (*callback)(void);
    Entry();
};

Entry::Entry()
{
    id = sub_140175420(sub_1402dd480);
    callback = sub_1402dd480;
}
