extern char g_14115d470;
struct Callback {
    void (**method)(void *, int, int);
    ~Callback() { (*method)((char *)this + 0x8, 0, 0); }
};
struct Owner {
    void *table, *data;
    Callback callback;
    ~Owner();
};
Owner::~Owner() { table = &g_14115d470; }
