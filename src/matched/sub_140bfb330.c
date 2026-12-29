struct Lock {
    void *handle;
    Lock(char *);
    ~Lock();
};
extern "C" void sub_140bfb1e0(Lock *, char *);
extern "C" void sub_140bfb410(Lock *);
inline Lock::Lock(char *p) { sub_140bfb1e0(this, p); }
inline Lock::~Lock() { sub_140bfb410(this); }
struct sub_140bfb330 {
    char *state;
    ~sub_140bfb330();
};
sub_140bfb330::~sub_140bfb330() {
    Lock guard(state + 0x80);
    state[0x91] = 0;
}
