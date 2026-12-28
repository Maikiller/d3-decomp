struct Obj {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual int m38();
    char pad[0x138]; void *x140;
    bool has() const { return x140 != 0; }
    bool ok() { return m38() && has(); }
};
int sub_140572fc0(Obj *p)
{
    if (p->ok())
        return 1;
    return 0;
}
