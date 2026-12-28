__int64 *sub_140aa85b0(void *, __int64 *);
__int64 sub_140aa8600(char *p) {
    __int64 value;
    return *sub_140aa85b0(p, &value) - *(__int64 *)(p + 0x1a0);
}
