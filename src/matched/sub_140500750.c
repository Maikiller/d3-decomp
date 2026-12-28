extern void sub_1401eacc0(void *p);
extern int sub_14019cd20(void *p);
extern char *sub_140197f00(void *p);
extern void sub_14050b7c0(void *p);
extern void sub_14050b410(void *p, int a, int b);

void sub_140500750(char *self)
{
    int was = (*(unsigned char *)(self + 0x18) >> 2) & 1;
    sub_1401eacc0(self);
    if (sub_14019cd20(self + 0xc80) && ((*(unsigned char *)(self + 0x18) >> 2) & 1) != was) {
        char *p = sub_140197f00(self + 0xc80);
        sub_14050b7c0(p);
        if (!(*(unsigned char *)(self + 0x18) & 4) && *(int *)(p + 0xab8) == *(int *)(self + 0xe88))
            sub_14050b410(p, -1, 1);
    }
}
