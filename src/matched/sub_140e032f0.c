extern "C" void sub_1409356b0(void *);
struct Exec { void (*run)(void *, void *, int); };
struct Fn {
    void *call; Exec *exec; char storage[0x18];
    ~Fn() { exec->run(storage, 0, 0); }
};
struct Member { ~Member() { sub_1409356b0(this); } };
struct sub_140e032f0 { Fn fn; Member m; ~sub_140e032f0(); };
sub_140e032f0::~sub_140e032f0() {}
