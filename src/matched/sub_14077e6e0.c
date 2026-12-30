extern int sub_14077e890(int);
extern unsigned char sub_140116340(void *, int);
int sub_14077e6e0(char *p, int value) {
    int i = sub_14077e890(value);
    if (i > 0 && i < *(int *)(p+0xe7a0)) return sub_140116340(p+0xe798, i);
    return 0;
}
