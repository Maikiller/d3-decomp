extern char *g_1416f5250;
extern void sub_14024d670(void *);
extern void *sub_140113ee0(void);
extern void sub_1401756f0(void *, void *);
void sub_1403c5c70(void) {
    void **slot = (void **)(g_1416f5250 + 0xa78);
    sub_14024d670(*slot);
    sub_1401756f0(*slot, sub_140113ee0());
    *slot = 0;
}
