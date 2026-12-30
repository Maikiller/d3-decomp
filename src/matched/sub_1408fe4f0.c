extern "C" void sub_14017b950(void*, void*, void*);
struct Msg {
    char prefix[0x10]; unsigned bits; char pad[0x14]; void **v;
    bool has() const { return (bits & 8) != 0; }
};
extern "C" bool sub_1408fe4f0(Msg *p, void *q) {
    if (p && p->has()) {
        sub_14017b950(q, p->v[0], p->v[1]);
        return true;
    }
    return false;
}
