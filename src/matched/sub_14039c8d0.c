int sub_14039c910(void *, char *);
void sub_14039c9b0(void *, char *, int);
void sub_14039c8d0(void *p, char *q) {
    sub_14039c9b0(p, q, sub_14039c910(p, q + 0x30));
}
