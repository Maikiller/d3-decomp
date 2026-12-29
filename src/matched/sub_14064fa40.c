extern "C" { void *sub_1401f7cd0(void *, void *); void *sub_14010e1b0(void *, void *); void sub_14064f720(void *, void *, void *, void *, void *); }
extern "C" void sub_14064fa40(char *self, void *x)
{
    void *k = x;
    sub_14064f720(self, sub_14010e1b0(self + 0x20, &k), sub_14010e1b0(self + 0x18, &k), sub_14010e1b0(self + 0x10, &k), sub_1401f7cd0(self + 0x8, &k));
}
