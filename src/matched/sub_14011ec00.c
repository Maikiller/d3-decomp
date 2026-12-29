struct Params {
    int size; char pad0[0x14]; void *a; char pad1[0x68]; void *b; char pad2[8]; int c; char pad3[0x2c];
};
struct sub_140119760 {
    char d[8];
    sub_140119760();
    ~sub_140119760();
    bool sub_14011b690(Params *);
};
extern "C" bool sub_14011ec00(void *a, void *b, int c) {
    sub_140119760 o;
    Params p;
    p.size = 0xc8;
    p.a = a;
    p.b = b;
    p.c = c;
    return o.sub_14011b690(&p);
}
