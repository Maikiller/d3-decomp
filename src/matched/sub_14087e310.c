extern "C" void *g_1417aa4e0;
extern "C" char *sub_1406fe1c0(void *, int, int);
extern "C" void sub_1406ff870(void *, char **);

struct Handle {
    char *item;
    ~Handle() {
        char *copy = item;
        sub_1406ff870(g_1417aa4e0, &copy);
    }
};
extern "C" int sub_14087e310(int id) {
    char *entry = sub_1406fe1c0(g_1417aa4e0, id, 0);
    Handle h = {entry};
    int value = *(int *)(entry + 0xc);
    return value;
}
