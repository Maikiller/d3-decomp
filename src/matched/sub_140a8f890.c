void sub_140a90660(char *, int);
struct Result {
    Result(void *a, void *b);
    ~Result();
};
extern "C" void sub_14017b820(Result *, void *, void *);
inline Result::Result(void *a, void *b) { sub_14017b820(this, a, b); }
struct Owner { Result sub_140a8f890(); };
Result Owner::sub_140a8f890() {
    char *p = (char *)this;
    sub_140a90660(p, 0);
    return Result(*(void **)(p + 0x60), *(void **)(p + 0x68));
}
