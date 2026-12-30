extern "C" void sub_140175be0(void *);
extern int sub_140175c80(const char *, unsigned __int64, unsigned __int64, unsigned __int64, const char *, unsigned __int64);
struct Str {
    char *data;
    unsigned __int64 size;
    unsigned __int64 cap;
    char buf[0x10];
    int compare(const char *str, unsigned __int64 n) const { return sub_140175c80(data, size, 0, size, str, n); }
    ~Str() { if (!(cap & 0x8000000000000000)) sub_140175be0(data); }
};
struct Item { Str sub_14017a500(); };
struct Array {
    Item **data;
    unsigned __int64 size;
    Item **begin() { return data; }
    Item **end() { return data + size; }
};
extern char g_141040a48[];
extern char *sub_14036fb10();
extern void *sub_140344e10(void *, int, int);
extern bool sub_1406e9dc0(void *);
extern void sub_140490630(int);
void sub_140491fc0(Array *a) {
    for (Item **it = a->begin(); it != a->end(); ++it) {
        int r = (*it)->sub_14017a500().compare(g_141040a48, 0x20);
        if (!r) {
            char *c = *(char **)(*(char **)(sub_14036fb10() + 0x20) + 0x130);
            if (c) {
                void *p = sub_140344e10(c, 4, 1);
                if (p && !sub_1406e9dc0(p))
                    sub_140490630(0x190);
            }
            return;
        }
    }
}
