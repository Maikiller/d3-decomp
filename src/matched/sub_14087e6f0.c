extern "C" void *g_1417aa4e0;
extern "C" void *sub_1406fe1c0(void *, int, int);
extern "C" int sub_14087e6b0(void *, int);
extern "C" void sub_1406ff870(void *, void **);
struct Handle { void *item; Handle(int k) : item(sub_1406fe1c0(g_1417aa4e0, k, 0)) {} ~Handle() { void *copy = item; sub_1406ff870(g_1417aa4e0, &copy); } };
extern "C" int sub_14087e6f0(int key, int arg) { Handle h(key); return sub_14087e6b0(h.item, arg); }
