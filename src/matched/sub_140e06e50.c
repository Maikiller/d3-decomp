struct sub_1409356b0 { char data[0x30]; ~sub_1409356b0(); };
struct sub_14095a2d0 { char data[0x30]; ~sub_14095a2d0(); };
typedef void (*Release)(void *, int, int);
struct Action {
    Release *table;
    char data[0x10];
    ~Action() { (*table)(data, 0, 0); }
};
struct Inner {
    void *context;
    Action payload;
    sub_14095a2d0 first;
    sub_1409356b0 second;
    ~Inner() {}
};
struct sub_140dfbfa0 {
    void *head;
    Inner inner;
    sub_140dfbfa0(void **, void **, void *, void *, void *);
};
struct Action2 {
    Release *table;
    char data[0x10];
    ~Action2() { Release f = *table; f(data, 0, 0); }
};
struct sub_140dfe780 {
    void *head;
    Action2 action;
    void *context;
    sub_140dfe780(const sub_140dfbfa0 &);
};
extern char g_140e0c820;
extern void sub_140e2b710(void *, const sub_140dfe780 &);
static __forceinline void post(void *p, const sub_140dfbfa0 &made) {
    sub_140dfe780 bound(made);
    sub_140e2b710(p, bound);
}
void sub_140e06e50(void *p, void *a, void *b, void *c) {
    void *context = p;
    void *callback = &g_140e0c820;
    post(p, sub_140dfbfa0(&callback, &context, a, b, c));
}
