extern "C" {
    struct String { void *data; unsigned __int64 size; };
    char *sub_1406086d0(void *);
    String *sub_140607670(char *);
    void sub_14017b950(String *, void *, unsigned __int64);
    void *sub_140175460(unsigned __int64);

    void sub_140970a50(char *);
}

struct sub_14096ede0 {
    char storage[0x28];
    sub_14096ede0();
    void *operator new(unsigned __int64 n) { return sub_140175460(n); }
    void operator delete(void *);
};
extern "C" {
    void sub_1408fdb40(void *ctx, String *src, void *value) {
        char *msg = sub_1406086d0(ctx);
        String *dest = sub_140607670(msg);
        if (dest != src)
            sub_14017b950(dest, src->data, src->size);
        *(int *)(msg + 0x10) |= 2;
        char *field = *(char **)(msg + 0x20);
        if (!field) {
            field = (char *)new sub_14096ede0;
            *(char **)(msg + 0x20) = field;
        }
        if (*(int *)(field + 0x20) != 2) {
            sub_140970a50(field);
            *(int *)(field + 0x20) = 2;
        }
        *(void **)(field + 0x18) = value;
    }
}
