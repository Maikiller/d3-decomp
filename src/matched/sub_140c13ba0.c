typedef void (*Method)(void *, void *);
extern "C" void sub_140c13ba0(char *p) noexcept
{
    void *q = *(void **)(p + 0x18);
    if (q) {
        char **obj = *(char ***)p;
        (*(Method *)(*obj + 0x38))(obj, q);
    }
}
