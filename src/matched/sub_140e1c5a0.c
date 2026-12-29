extern "C" void sub_14092f430(void *);
struct Exec { void (*run)(void *, void *, int); };
struct Fn {
    void *call; Exec *exec; char storage[0x18];
    ~Fn() { exec->run(storage, 0, 0); }
};
struct Member { ~Member() { sub_14092f430(this); } };
struct sub_140e1c5a0 { Fn fn; Member m; ~sub_140e1c5a0(); };
sub_140e1c5a0::~sub_140e1c5a0() {}
