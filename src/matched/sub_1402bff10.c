extern void sub_1402c74d0(void);
extern int sub_140175420(void (*callback)(void));

struct sub_1402bfed0 {
    void *data;
    sub_1402bfed0();
    ~sub_1402bfed0();
};

struct Entry : sub_1402bfed0 {
    int id;
    void (*callback)(void);
    Entry();
};

Entry::Entry()
{
    id = sub_140175420(sub_1402c74d0);
    callback = sub_1402c74d0;
}
