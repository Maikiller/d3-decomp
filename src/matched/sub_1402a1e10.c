extern void sub_1401203a0(void *);
struct Ref {
    char *ptr;
    Ref(const Ref &other) : ptr(other.ptr) {
        if (ptr)
            sub_1401203a0(ptr + 16);
    }
    ~Ref();
};
extern void sub_1402aa410(Ref *, void *);

void sub_1402a1e10(const Ref *src, void *arg)
{
    Ref copy(*src);
    sub_1402aa410(&copy, arg);
}
