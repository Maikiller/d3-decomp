extern "C" int sub_140120230(void *);
extern "C" void sub_140175470(void *);
struct Block {
    void (*invoke)(void *, int);
    void (*destroy)(void *);
};
struct Ref {
    Block *ptr;
    ~Ref() {
        if (ptr) {
            if (!sub_140120230((char *)ptr + 0x10)) {
                Block *block = ptr;
                void (*destroy)(void *) = block->destroy;
                destroy((char *)block + 0x18);
                sub_140175470(block);
            }
            ptr = 0;
        }
    }
};
struct sub_140787c70 {
    char head[0x10];
    unsigned flags;
    unsigned pad;
    unsigned __int64 value;
    ~sub_140787c70();
    void set(unsigned __int64 v) { flags |= 1; value = v; }
};
struct sub_140784e40 : sub_140787c70 { sub_140784e40(); };
struct Key { int a; int b; };
extern "C" void *sub_1405db520();
extern "C" int sub_1405277d0();
extern "C" void sub_140577a40(void *, int, void *);
Ref sub_1406636a0(const Key &);
extern "C" void *sub_1402971a0(void *);
extern "C" void sub_14065c080(void *, const sub_140784e40 &, int, unsigned __int64, const Ref &);
struct Obj { virtual int id(); };
extern "C" void sub_140677d80(Obj *self, unsigned __int64 *value, void ***list)
{
    void *chat = sub_1405db520();
    int account = sub_1405277d0();
    if (*list && **list)
        sub_140577a40((char *)self + 0x4a8, account, list);
    sub_140784e40 msg;
    msg.set(*value);
    int id = self->id();
    void *target = sub_1402971a0(chat);
    Key key;
    key.a = id;
    key.b = account;
    Ref ref = sub_1406636a0(key);
    sub_14065c080(target, msg, 0x84, *value, ref);
}
