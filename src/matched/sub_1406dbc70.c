struct sub_14017db00 { char data[0x18]; sub_14017db00(); ~sub_14017db00(); };
struct Object {
    sub_14017db00 first, second;
    __int64 a, b, c;
    Object() : a(0), b(0), c(0x4d6ad) {}
};
inline void *operator new(size_t, void *p) { return p; }
Object *sub_1406dbc70(void *p) { return new(p) Object; }
