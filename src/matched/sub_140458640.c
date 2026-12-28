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
extern "C" void sub_14045a590(Ref, int, void *);

void sub_140458640(const Ref *ref, int id, void *arg) {
    sub_14045a590(*ref, id, arg);
}
