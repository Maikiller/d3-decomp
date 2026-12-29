extern void sub_140c389c0(void *);
extern void sub_140c38e70(void *);

void sub_140c39530(char **p) {
    if (p && *p) {
        *(void **)(*p + 0x30) = 0;
        sub_140c389c0(*p);
    }
    sub_140c38e70(p);
}
