typedef void (*Manage)(void *, void *, int);
struct Exec { Manage run; };
extern "C" Exec g_140fce128;
struct Fn {
    void *call; Exec *exec; char storage[0x10];
    Fn(Fn &&o) noexcept { Manage m = o.exec->run; m(storage, o.storage, 2); call = o.call; exec = o.exec; o.call = 0; o.exec = &g_140fce128; }
    ~Fn();
};
struct sub_140f17c20 { char d[0x28]; sub_140f17c20(sub_140f17c20 &&) noexcept; ~sub_140f17c20(); };
struct sub_140e01860 { char d[0xc8]; sub_140e01860(sub_140e01860 &&) noexcept; ~sub_140e01860(); };
struct Inner {
    Fn fn; sub_140f17c20 x; sub_140e01860 y; void *q;
    Inner(Fn &&f, sub_140f17c20 &&a, sub_140e01860 &&b, void *const &c)
        : fn(static_cast<Fn &&>(f)), x(static_cast<sub_140f17c20 &&>(a)), y(static_cast<sub_140e01860 &&>(b)), q(c) {}
};
struct Out {
    void *head; Inner in;
    Out(void *const &h, Fn &&f, sub_140f17c20 &&a, sub_140e01860 &&b, void *const &c)
        : head(h), in(static_cast<Fn &&>(f), static_cast<sub_140f17c20 &&>(a), static_cast<sub_140e01860 &&>(b), c) {}
    Out(Out &&);
    ~Out();
};
Out sub_140dfeba0(void *const &h, void *const &c, void *unused, sub_140e01860 &&b, sub_140f17c20 &&a, Fn &&f)
{
    return Out(h, static_cast<Fn &&>(f), static_cast<sub_140f17c20 &&>(a), static_cast<sub_140e01860 &&>(b), c);
}
