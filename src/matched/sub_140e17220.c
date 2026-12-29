extern "C" bool sub_140113ef0(void *);
extern "C" char g_140fce128, g_141201ae0, g_140fea350;
extern "C" void sub_140df1690(void *);
extern "C" void *sub_140175c00(unsigned __int64, int, const char *, int);
inline void *operator new(unsigned __int64, void *p) { return p; }
extern "C" void sub_14097cd10(void *, void *);
struct Str {
    char data[0x28];
    Str(Str &&o) { sub_14097cd10(this, &o); }
    ~Str();
};
typedef void (*Move)(void *, void *, int);
struct Fn {
    void *object;
    Move *table;
    char storage[0x10];
    Fn(Fn &o) {
        Move move = *o.table;
        move(storage, o.storage, 2);
        object = o.object;
        table = o.table;
        o.object = 0;
        o.table = (Move *)&g_140fce128;
    }
    ~Fn();
};
struct Item {
    Fn fn;
    Str text;
    void *extra;
    Item(Item &&o) : fn(o.fn), text(static_cast<Str &&>(o.text)), extra(o.extra) {}
};
struct Source { void *head; Item item; };
struct Node {
    void *head;
    Item item;
    Node(Source &s) : head(s.head), item(static_cast<Item &&>(s.item)) {}
};
extern "C" void **sub_140e17220(void **out, Source *src) {
    if (sub_140113ef0(src)) {
        out[0] = 0;
        out[1] = &g_140fce128;
    } else {
        out[0] = (void *)sub_140df1690;
        out[1] = &g_141201ae0;
        void *mem = sub_140175c00(sizeof(Node), 8, (const char *)&g_140fea350, 0x3b);
        out[2] = new (mem) Node(*src);
    }
    return out;
}
