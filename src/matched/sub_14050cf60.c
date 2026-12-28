extern void sub_1401eaac0(void *p);
extern int sub_14019cd20(void *p);
extern void *sub_140197f80(void *p);
extern void sub_1401ea1f0(void *a, void *b);
extern void sub_140514ce0(void *a, void *b);
extern void sub_14050d010(void *a, int z);

void sub_14050cf60(char *self)
{
    sub_1401eaac0(self);
    if (sub_14019cd20(self + 0xfa8)) {
        void *p = sub_140197f80(self + 0xfa8);
        sub_1401ea1f0(p, self + 0x30);
        if (*(int *)(self + 0xf60))
            sub_140514ce0(p, self + 0x30);
    } else if (*(int *)(self + 0xf60)) {
        sub_14050d010(self, 1);
    }
}
