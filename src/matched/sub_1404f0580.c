void *sub_140ead1e0(void);
void sub_1404f09f0(void);
void sub_1404e6c80(void *, int, void (*)(void));

void sub_1404f0580(volatile char *p) {
    void *value = sub_140ead1e0();
    *(void *volatile *)(p + 0x328) = value;
    sub_1404e6c80((char *)p + 0x2d8, *(volatile int *)p, sub_1404f09f0);
}
