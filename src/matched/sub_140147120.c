extern "C" void sub_1401204b0(void *);
extern "C" void sub_140157630(void *);
struct Handle {
    void *ptr;
    ~Handle() { sub_140157630(ptr); }
};
struct Owner {
    Handle handle;
    bool active;
    ~Owner() {
        if (active && handle.ptr) sub_1401204b0(handle.ptr);
        active = false;
    }
};
void sub_140147120(Owner *p) { p->~Owner(); }
