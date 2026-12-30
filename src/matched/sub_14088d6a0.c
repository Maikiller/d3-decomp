extern "C" void *memset(void *, int, unsigned __int64);
void sub_140523580(char *);
struct Repeated;
void sub_140af70a0(Repeated *);
struct Repeated {
    void *data; int count;
    void Clear() { count = 0; if (data) sub_140af70a0(this); }
};
void sub_14088d6a0(char *p) {
    *(__int64 *)(p + 0x30) = 0;
    *(int *)(p + 0x38) = 0;
    sub_140523580(p + 0x18);
    memset(p + 0x10, 0, 4);
    Repeated *r = (Repeated *)(p + 0x8);
    if (r->data) sub_140af70a0(r);
}
