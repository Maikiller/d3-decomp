#pragma code_seg(".aux")
extern "C" char g_140fce128;
struct Handler {
    void *state;
    void (**ops)(void *, void *, int);
    char storage[0x10];
    Handler() {}
    __forceinline Handler(Handler *src) {
        void (*f)(void *, void *, int) = *src->ops;
        f(storage, src->storage, 0x2);
        state = src->state;
        ops = src->ops;
        src->state = 0;
        src->ops = (decltype(src->ops))&g_140fce128;
    }
    ~Handler();
};
struct sub_140edc590 { char d[0x60]; sub_140edc590(void *); ~sub_140edc590(); };
typedef sub_140edc590 Data;
struct Member {
    Handler handler;
    Data data;
    void *value;
    __forceinline Member(void *arg, Handler *src, void **v) : handler(src), data(arg) {
        value = *v;
    }
};
struct Node {
    void *key;
    Member member;
    __forceinline Node(void **k, void **v, void *arg, Handler *src) : key(*k), member(arg, src, v) {}
    ~Node();
};
#pragma code_seg()
Node sub_140deb850(void **k, void **v, void *unused, void *arg, Handler *src) {
    return Node(k, v, arg, src);
}
