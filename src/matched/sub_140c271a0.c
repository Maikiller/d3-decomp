extern int sub_140c271d0(void *);
extern void sub_140c27a70(void *);
int sub_140c271a0(char *p) {
    int result = sub_140c271d0(p);
    if (!result) sub_140c27a70(*(void **)(p + 0x28));
    return result;
}
