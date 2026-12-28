char sub_140887620(void *);
int sub_14015a910(void *);
int sub_14071a800(void *p) {
    void *q = *(void **)((char *)p + 0x8);
    if (sub_140887620(p)) return 0;
    return sub_14015a910(*(void **)((char *)q + 0x8));
}
