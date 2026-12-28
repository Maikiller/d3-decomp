struct Tag {};
extern "C" void *sub_140175460(unsigned __int64);
extern "C" void sub_140175be0(void *);
struct sub_140b07eb0 {
    char data[0x60];
    sub_140b07eb0();
    void *operator new(unsigned __int64 n) { return sub_140175460(n); }
    void operator delete(void *);
};
struct Array {
    void **data; unsigned __int64 count; unsigned __int64 capacity : 63; unsigned __int64 fixed : 1;
    void **sub_14019ceb0(unsigned __int64);
};
extern "C" void sub_140192d40(void **, void **, void **, Tag);
__forceinline void push(Array *a, void *const &v) {
    if (a->count < a->capacity) a->data[a->count] = v;
    else {
        void **next = a->sub_14019ceb0(a->capacity + 1);
        next[a->count] = v;
        Tag tag;
        sub_140192d40(a->data, a->data + a->count, next, tag);
        if (!a->fixed) sub_140175be0(a->data);
        a->data = next;
        a->fixed = 0;
    }
    ++a->count;
}
extern "C" sub_140b07eb0 *sub_140ae14e0(char *p) {
    sub_140b07eb0 *v = new sub_140b07eb0;
    push((Array *)(p + 0x90), v);
    return v;
}
