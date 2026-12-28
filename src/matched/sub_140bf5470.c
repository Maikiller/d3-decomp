void sub_140bf5dd0(void *, void *, void *, void *);
extern "C" void sub_140bf5470(char *p) noexcept
{
    void *q = *(void **)(p + 0x8);
    sub_140bf5dd0(*(void **)p, q, q, *(void **)(p + 0x10));
}
