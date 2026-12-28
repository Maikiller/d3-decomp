extern "C" void sub_140178f70(void *, int *, int);
struct Ref {
    void *ptr;
    char *owner;
    Ref(const Ref &src) : ptr(src.ptr), owner(src.owner) {
        if (owner) {
            int count = 1;
            sub_140178f70(owner + 0xc, &count, 0);
        }
    }
    ~Ref();
};
extern "C" void sub_14045a3d0(Ref, int, void *);

void sub_1404586b0(const Ref *ref, int id, void *arg) {
    sub_14045a3d0(*ref, id, arg);
}
