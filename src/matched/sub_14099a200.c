extern "C" void sub_140af9460(int, void *, void *);
extern "C" void sub_140af92f0(int, void *, void *);
extern "C" void sub_140af9710(int, int, void *);
extern "C" void sub_140b04570(void *, void *);
extern "C" char *g_1418091c8;
struct Unknown { void *a; __int64 size; };
struct Meta {
    Unknown *ptr;
    bool have() const { return ptr != 0 && ptr->size != 0; }
};
struct Msg {
    bool has(int i) const { return (*(unsigned *)((char *)this + 0x10) & (1u << i)) != 0; }
    void *m() const {
        void *v = *(void **)((char *)this + 0x18);
        return v ? v : *(void **)(g_1418091c8 + 0x18);
    }
    void f(void *out) const {
        if (has(0)) sub_140af9460(1, m(), out);
        if (has(1)) sub_140af92f0(2, *(void **)((char *)this + 0x20), out);
        if (has(2)) sub_140af9710(3, *(int *)((char *)this + 0x28), out);
        if (((Meta *)((char *)this + 0x8))->have())
            sub_140b04570((char *)this + 0x8, out);
    }
};
extern "C" void sub_14099a200(Msg *p, void *out) { p->f(out); }
