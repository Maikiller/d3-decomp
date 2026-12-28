typedef struct { char pad[0x18]; unsigned char f18; } S;
extern __int64 *sub_1401ba3b0(void);
extern void sub_1401ba4e0(void *d, __int64 id, void *name);
extern void sub_1401eacc0(void *a, int b);
extern char *qword_1416f5250;
#define I(o) (*(int *)((char *)a + (o)))

void sub_140207030(char *a, int b)
{
    if (b)
        I(0xc68) = 0;
    else
        I(0xc6c) = 0;
    if (b != ((((S *)a)->f18 >> 2) & 1)) {
        if (!*(void **)(a + 0xe88) && !b) {
            __int64 *x = sub_1401ba3b0();
            if ((__int64 *)(a + 0xa60) != x)
                sub_1401ba4e0(a + 0xa60, *x, x + 1);
            I(0xc68) = *(int *)(qword_1416f5250 + 0x20);
            I(0xc88) = 1;
            return;
        }
        sub_1401eacc0(a, b);
    }
}
