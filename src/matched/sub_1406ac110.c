typedef void (*Manage)(void *, const void *, int);
struct Callback {
    void *function;
    Manage *ops;
    union State { void *pair[2]; char local[0x10]; } state;
    Callback(const Callback &source) {
        Manage copy = *source.ops;
        copy(&state, &source.state, 1);
        function = source.function;
        ops = source.ops;
    }
    ~Callback() noexcept(false) { (*ops)(&state, 0, 0); }
};
extern "C" void sub_1406ab620(void *, void *, Callback);
extern "C" void sub_1406ac110(void *p, void *a, Callback source) {
    sub_1406ab620(p, a, source);
}
