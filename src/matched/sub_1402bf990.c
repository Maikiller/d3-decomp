extern void sub_1402c8920(void);
extern int sub_140175420(void (*callback)(void));

struct sub_1402bf950 {
    void *data;
    sub_1402bf950();
    ~sub_1402bf950();
};

struct Entry : sub_1402bf950 {
    int id;
    void (*callback)(void);
    Entry();
};

Entry::Entry()
{
    id = sub_140175420(sub_1402c8920);
    callback = sub_1402c8920;
}
