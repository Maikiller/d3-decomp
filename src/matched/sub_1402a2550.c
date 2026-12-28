struct sub_1402a24c0 {
    char data[0x98];
    sub_1402a24c0();
    ~sub_1402a24c0();
};
extern char sub_14103e4b8;
extern void sub_140175490(void *, int);

struct Owner : sub_1402a24c0 {
    char storage[16];
    void *data;
    int count;
    Owner();
};

Owner::Owner()
{
    *(void **)this = &sub_14103e4b8;
    data = 0;
    count = 0;
    sub_140175490(storage, 12);
}
