struct U { void *p; __int64 n; };
extern "C" int sub_140b01e10(void *);
struct M {
    void *vt; U *meta; unsigned has[1]; int cached;
    bool has_a() const { return (has[0] & 1u) != 0; }
    bool have() const { return meta && meta->n; }
    int ByteSize() {
        int total = 0;
        if (has[0] & 0xffu) { if (has_a()) total += 1 + 4; }
        if (have()) { int t = total + sub_140b01e10(&meta); cached = t; return t; }
        cached = total; return total;
    }
};
extern "C" int sub_14086d520(M *m) { return m->ByteSize(); }
