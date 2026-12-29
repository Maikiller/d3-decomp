extern char g_1415c0ef0, g_1415c1100;
extern int sub_14019cd20(void *);
extern void *sub_140197c40(void *);
extern void *sub_14036fb10(void);
extern int sub_140120230(void *);
extern void sub_140175470(void *);
extern void sub_1402ac730(void **, void **);
struct Handle {
    void *obj;
    ~Handle() { if (obj) { if (!sub_140120230((char *)obj + 0x10)) { void *v = obj; (*(void (**)(void *))((char *)v + 8))((char *)v + 0x18); sub_140175470(v); } obj = 0; } }
};
struct Temp : Handle { __forceinline Temp() { sub_1402ac730(&obj, &obj); } };
__forceinline void notify(void *p) {
    if (sub_14019cd20(p)) {
        void *o = sub_140197c40(p);
        void (*f)(void *, int) = *(void (**)(void *, int))((char *)*(void **)o + 0x128);
        f(o, 0);
    }
}
void sub_1402bf0e0(void *unused)
{
    notify(&g_1415c0ef0);
    notify(&g_1415c1100);
    void *table = *(void **)((char *)*(void **)((char *)sub_14036fb10() + 0x20) + 0x48);
    void (*f)(void *, void **) = *(void (**)(void *, void **))((char *)*(void **)table + 0x100);
    Temp t;
    f(table, &t.obj);
}
