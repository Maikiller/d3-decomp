extern "C" char g_140fce128;
struct Handler {
    void *state;
    void (**ops)(void *, void *, int);
    char storage[0x10];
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
struct Tail;
extern "C" void sub_140934b00(Tail *, Tail *);
struct Tail { char d[8]; __forceinline Tail(Tail &x) { sub_140934b00(this, &x); } ~Tail(); };
struct Owner { Handler handler; Tail tail; Owner(Owner *); };
Owner::Owner(Owner *x) : handler(&x->handler), tail(x->tail) {}
