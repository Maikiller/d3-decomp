extern "C" void sub_14095a2d0(void *);
struct Exec { void (*run)(void *, void *, int); };
struct Fn {
    void *call; Exec *exec; char storage[0x18];
    ~Fn() { exec->run(storage, 0, 0); }
};
struct Member { ~Member() { sub_14095a2d0(this); } };
struct sub_140e03260 { Fn fn; Member m; ~sub_140e03260(); };
sub_140e03260::~sub_140e03260() {}
