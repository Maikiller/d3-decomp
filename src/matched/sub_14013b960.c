unsigned char sub_14013cce0(void *);
void sub_140139940(void *);

void sub_14013b960(char *p) {
    while (!p[0x29]) {
        if (sub_14013cce0(p))
            sub_140139940(p);
    }
}
