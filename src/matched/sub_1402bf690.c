extern void sub_1402c8f80(void);
extern int sub_140175420(void (*callback)(void));

struct sub_1402bf650 {
    void *data;
    sub_1402bf650();
    ~sub_1402bf650();
};

struct Entry : sub_1402bf650 {
    int id;
    void (*callback)(void);
    Entry();
};

Entry::Entry()
{
    id = sub_140175420(sub_1402c8f80);
    callback = sub_1402c8f80;
}
