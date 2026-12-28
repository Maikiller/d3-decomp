struct Pair { void *first, *second; };
extern __int64 sub_1402c08d0(void *, const Pair &);
extern void *sub_1402adb90(void *, __int64);
void *sub_1405dfac0(char *p, void *a, void *b) {
    __int64 item;
    {
        struct Pair pair = { b, a };
        item = sub_1402c08d0(p + 0x8, pair);
    }
    return sub_1402adb90(p, item);
}
