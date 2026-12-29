extern "C" bool sub_14071e310(void *);
struct Sub {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bool IsInitialized() const;
};
struct Def { char d[0xb0]; Sub *s; };
extern "C" Def *g_14180b028;
struct Bits {
    unsigned v;
    __forceinline bool b7() const { return (v & 0x80u) != 0; }
};
bool sub_140b0bc40(char *m)
{
    if (!sub_14071e310(m + 0x20))
        return false;
    if (!sub_14071e310(m + 0x38))
        return false;
    if (!sub_14071e310(m + 0x50))
        return false;
    if (!sub_14071e310(m + 0x68))
        return false;
    if (((Bits *)(m + 0x10))->b7()) {
        Sub *s = *(Sub **)(m + 0xb0) ? *(Sub **)(m + 0xb0) : g_14180b028->s;
        if (!s->IsInitialized())
            return false;
    }
    return true;
}
