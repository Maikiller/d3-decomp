extern void sub_140cc3390(void *, char *);
extern void sub_140c84c10(char *, unsigned char);
void sub_140d1f670(char *p, unsigned char flag) {
    void *obj = *(char **)(p + 0xd8);
    if (obj) sub_140cc3390(obj, p);
    sub_140c84c10(p, flag);
}
