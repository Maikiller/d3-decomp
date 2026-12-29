extern "C" int sub_140b01e10(void *);
struct U { void *a; void *b; };
__forceinline bool Has(char *self, int i) { return (*(unsigned *)(self + 0x10) & (1u << i)) != 0; }
extern "C" int sub_1409a8620(char *self)
{
    int n = 0;

    if (*(unsigned *)(self + 0x10) & 0xff) {
        if (Has(self, 0)) n = 5;
        if (Has(self, 1)) n += 5;
        if (Has(self, 2)) n += 5;
    }
    U **u = (U **)(self + 0x8);
    if (*u && (*u)->b) n += sub_140b01e10(u);
    *(int *)(self + 0x14) = n;
    return n;
}
