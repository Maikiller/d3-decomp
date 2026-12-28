extern void sub_1402c5dd0(void);
extern int sub_140175420(void (*callback)(void));

struct sub_1402bfc50 {
    void *data;
    sub_1402bfc50();
    ~sub_1402bfc50();
};

struct Entry : sub_1402bfc50 {
    int id;
    void (*callback)(void);
    Entry();
};

Entry::Entry()
{
    id = sub_140175420(sub_1402c5dd0);
    callback = sub_1402c5dd0;
}
