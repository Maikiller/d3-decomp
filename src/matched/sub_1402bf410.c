extern void sub_1402c65d0(void);
extern int sub_140175420(void (*callback)(void));

struct sub_1402bf3d0 {
    void *data;
    sub_1402bf3d0();
    ~sub_1402bf3d0();
};

struct Entry : sub_1402bf3d0 {
    int id;
    void (*callback)(void);
    Entry();
};

Entry::Entry()
{
    id = sub_140175420(sub_1402c65d0);
    callback = sub_1402c65d0;
}
