extern "C" {
    extern void *g_1417657d0;
    int sub_14072fe60(void *, int);
    int sub_14072f740(void *, int);
    char *sub_1406fe1c0(void *, int, int);
    void sub_1406ff870(void *, char **);
}
struct Handle {
    char *ptr;
    ~Handle() { char *value = ptr; sub_1406ff870(g_1417657d0, &value); }
};

extern "C" int sub_140882340(int id, char *p, int fallback, int key) {
    if (sub_14072fe60(*(void **)(p + 0xb0), key))
        return sub_14072f740(*(void **)(p + 0xb0), key);
    Handle h = {sub_1406fe1c0(g_1417657d0, id, 0)};
    return sub_14072f740(*(void **)(h.ptr + 0x60), fallback);
}
