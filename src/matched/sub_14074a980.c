struct Sub { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual bool IsInitialized() const; };
struct M {
    void *vt;
    void *unk;
    unsigned has[2];
    Sub *a;
    Sub *b;
    char pad[0x20];
    Sub *c;
    bool has_a() const { return (has[0] & 0x1u) != 0; }
    bool has_b() const { return (has[0] & 0x2u) != 0; }
    bool has_c() const { return (has[0] & 0x80u) != 0; }
    const Sub &ma() const;
    const Sub &mb() const;
    const Sub &mc() const;
};
extern "C" M *g_14175fc60;
inline const Sub &M::ma() const { return a ? *a : *g_14175fc60->a; }
inline const Sub &M::mb() const { return b ? *b : *g_14175fc60->b; }
inline const Sub &M::mc() const { return c ? *c : *g_14175fc60->c; }
extern "C" bool sub_14074a980(const M *self)
{
    if ((self->has[0] & 0x7) != 0x7)
        return false;
    if (self->has_a()) {
        if (!self->ma().IsInitialized())
            return false;
    }
    if (self->has_b()) {
        if (!self->mb().IsInitialized())
            return false;
    }
    if (self->has_c()) {
        if (!self->mc().IsInitialized())
            return false;
    }
    return true;
}
