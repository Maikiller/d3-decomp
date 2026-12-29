int sub_1406ecf80(void);
static __forceinline bool isRanged(int n) { return !((n - 2) & 0xfffffffc) && n != 3; }
int sub_1406edaa0(void) {
    int n = sub_1406ecf80();
    if (isRanged(n)) return true;
    return n == 6;
}
