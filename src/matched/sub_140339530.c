extern "C" void sub_140175be0(void *);
extern "C" void sub_140175470(void *, size_t);
struct Storage {
    void *header, *data;
    __int64 count, capacity;
    ~Storage() {
        if (capacity >= 0) {
            sub_140175be0(data);
            data = 0;
        }
    }
};
struct Array : Storage {
    void operator delete(void *p, size_t size) { sub_140175470(p, size); }
};
extern "C" Array *g_14166f080;
extern "C" void sub_140339530()
{
    delete g_14166f080;
    g_14166f080 = 0;
}
