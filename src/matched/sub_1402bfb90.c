extern void sub_1402cca90(void);
extern int sub_140175420(void (*callback)(void));

struct sub_1402bfb50 {
    void *data;
    sub_1402bfb50();
    ~sub_1402bfb50();
};

struct Entry : sub_1402bfb50 {
    int id;
    void (*callback)(void);
    Entry();
};

Entry::Entry()
{
    id = sub_140175420(sub_1402cca90);
    callback = sub_1402cca90;
}
