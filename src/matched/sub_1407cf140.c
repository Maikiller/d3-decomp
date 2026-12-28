extern void *g_1417657d0;
extern "C" void *sub_1406fe1c0(void *, int, int);
extern "C" int sub_14072f650(void *, int);
extern "C" void sub_1406ff870(void *, void **);
struct Ref {
    void *ptr;
    ~Ref() {
        void *q = ptr;
        sub_1406ff870(g_1417657d0, &q);
    }
};
int sub_1407cf140(int id) {
    Ref r = { sub_1406fe1c0(g_1417657d0, id, 0) };
    return sub_14072f650(*(void **)((char *)r.ptr + 0x60), 0x10014);
}
