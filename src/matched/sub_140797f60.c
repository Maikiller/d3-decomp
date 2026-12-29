struct Message {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual bool IsInitialized() const;
};
extern "C" void *g_14178f630;
__forceinline bool has_bit(const void *m, int i) { return (*(const unsigned *)((const char *)m + 0x10) & (1u << (i % 32))) != 0; }
__forceinline const Message &child(const void *m, int off) {
    const Message *c = *(const Message *const *)((const char *)m + off);
    return c ? *c : **(const Message *const *)((const char *)g_14178f630 + off);
}
extern "C" bool sub_140797f60(void *msg)
{
    if (((*(int *)((char *)msg + 0x10)) & 7) != 7) return false;
    if (has_bit(msg, 0)) { if (!child(msg, 0x18).IsInitialized()) return false; }
    if (has_bit(msg, 1)) { if (!child(msg, 0x20).IsInitialized()) return false; }
    if (has_bit(msg, 2)) { if (!child(msg, 0x28).IsInitialized()) return false; }
    return true;
}
