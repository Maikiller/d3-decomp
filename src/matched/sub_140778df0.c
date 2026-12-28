extern "C" { extern void *g_1417915b0; char *sub_1406fe1c0(void *, int, void *); void sub_1406ff870(void *, char **); }
struct Handle {
    char *p;
    __forceinline Handle(int id) : p(sub_1406fe1c0(g_1417915b0, id, 0)) {}
    __forceinline ~Handle() { char *t = p; p = t; sub_1406ff870(g_1417915b0, &p); }
    int flag() const { return (*(unsigned *)(p + 0xb0) >> 0xa) & 1; }
};
struct H { char *p; __forceinline ~H() { sub_1406ff870(g_1417915b0, &p); } };
extern "C" int sub_140778df0(int id) { H h; char *raw = sub_1406fe1c0(g_1417915b0, id, 0); h.p = raw; int r = (*(unsigned *)(raw + 0xb0) >> 0xa) & 1; h.p = raw; return r; }
