extern "C" char g_140fce128;
extern "C" void sub_140984440(void *, void *);
typedef void (*Op)(void *, void *, int);
struct Callback {
    void *object; Op *ops; char data[16];
    __forceinline Callback(Callback &f) { Op op = f.ops[0]; op(data, f.data, 2); object = f.object; ops = f.ops; f.object = 0; f.ops = (Op *)&g_140fce128; }
    ~Callback();
};
struct M { char d[0x60]; __forceinline M(void *s) { sub_140984440(this, s); } ~M(); };
struct Member {
    Callback cb; M m; void *value;
    __forceinline Member(Callback &from, void *source, void **v) : cb(from), m(source), value(*v) {}
};
struct Owner {
    void *id; Member member;
    __forceinline Owner(void **key, Callback &from, void *source, void **v) : id(*key), member(from, source, v) {}
    ~Owner();
};
Owner sub_140de76e0(void **key, void **v, void *source, Callback &from) { return Owner(key, from, source, v); }
