extern "C" char g_140fea350;
extern "C" void *sub_140175c00(unsigned, unsigned, char *, int);
extern "C" void sub_140175be0(void *);
struct Item;
extern "C" void sub_1408b9400(Item *, const Item *);
struct sub_1408b95f0 { char d[0x30]; ~sub_1408b95f0(); };
struct Item { sub_1408b95f0 m; Item(const Item &x) { sub_1408b9400(this, &x); } __forceinline ~Item() {} };
inline void *operator new(unsigned __int64, void *mem) { return mem; }
inline void operator delete(void *p, void *) { sub_140175be0(p); }
extern "C" void sub_14057a990(Item **a, Item **b, int op)
{
    switch (op) {
    case 0: { Item *item = *a; item->~Item(); sub_140175be0(item); break; }
    case 1: *a = new(sub_140175c00(0x30, 8, &g_140fea350, 0xc4)) Item(**b); break;
    case 2: *a = *b; break;
    case 3: *b = *a; break;
    }
}
