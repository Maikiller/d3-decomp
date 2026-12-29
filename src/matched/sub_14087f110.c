extern "C" void *g_1417b4b80;
extern "C" void *sub_1406fe1c0(void *, int, int);
extern "C" int sub_14087f070(void *, int);
extern "C" void sub_1406ff870(void *, void **);
struct Handle { void *item; Handle(int k) : item(sub_1406fe1c0(g_1417b4b80, k, 0)) {} ~Handle() { void *copy = item; sub_1406ff870(g_1417b4b80, &copy); } };
extern "C" int sub_14087f110(int key, int arg) { Handle h(key); return sub_14087f070(h.item, arg); }
