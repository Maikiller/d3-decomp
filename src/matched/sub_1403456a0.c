extern void (*g_14166f098)(void *);
void sub_140345780(void *);
void sub_140345600(void);
struct Scope {
    void (*callback)(void *);
    __forceinline Scope() : callback(g_14166f098) {}
};
void sub_1403456a0(void *p) {
    Scope s;
    sub_140345780(p);
    sub_140345600();
    if (s.callback) s.callback(p);
}
