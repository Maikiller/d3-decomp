extern void sub_140c42c10(void *, char *);

int sub_140c50db0(void *p, char *state) {
    *(unsigned *)(state + 0x64) &= ~2u;
    sub_140c42c10(p, state);
    return 0;
}
