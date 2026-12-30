struct Item { virtual ~Item(); };
struct Msg {
    char pad[0x18];
    Item *item;
    char gap[0x10];
    int count;
};
extern Msg *g_1418098b8;
extern "C" void sub_1409c5880(Msg *);
extern "C" void sub_1409c5770(Msg *p) {
    if (p->count) sub_1409c5880(p);
    if (p != g_1418098b8) delete p->item;
}
