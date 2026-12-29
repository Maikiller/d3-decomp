extern char g_1411415c0;
struct Result { void *table;
    __int64 value; };
void sub_140c18010(void *, void *, int, struct Result *);

int sub_1409e78a0(void *p, void *key) {
    struct Result r = {
        &g_1411415c0, 0
    };
    sub_140c18010(p, key, 0, &r);
    return (int)r.value;
}
