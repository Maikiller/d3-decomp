extern "C" void sub_140af92b0(int, int, void *);
extern "C" void sub_140af94e0(int, int, void *);
extern "C" void sub_140b04570(void *, void *);
struct Unknown { void *a; __int64 size; };
struct Meta {
    Unknown *ptr;
    bool have() const { return ptr != 0 && ptr->size != 0; }
};
struct Msg {
    bool has(int i) const { return (*(unsigned *)((char *)this + 0x10) & (1u << i)) != 0; }
    void f(void *out) const {
        if (has(0)) sub_140af92b0(1, *(int *)((char *)this + 0x18), out);
        if (has(1)) sub_140af94e0(2, *(int *)((char *)this + 0x1c), out);
        if (has(2)) sub_140af94e0(3, *(int *)((char *)this + 0x20), out);
        if (((Meta *)((char *)this + 0x8))->have())
            sub_140b04570((char *)this + 0x8, out);
    }
};
extern "C" void sub_1408730d0(Msg *p, void *out) { p->f(out); }
