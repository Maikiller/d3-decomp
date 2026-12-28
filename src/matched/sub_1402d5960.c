extern void sub_1402d6cd0(void);
extern int sub_140175420(void (*callback)(void));

struct sub_1402d5920 {
    void *data;
    sub_1402d5920();
    ~sub_1402d5920();
};

struct Entry : sub_1402d5920 {
    int id;
    void (*callback)(void);
    Entry();
};

Entry::Entry()
{
    id = sub_140175420(sub_1402d6cd0);
    callback = sub_1402d6cd0;
}
