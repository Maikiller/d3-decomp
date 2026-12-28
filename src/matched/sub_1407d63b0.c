extern void sub_140175490(void *, int);
extern void *sub_1401757a0(int, int, int, int);
extern void sub_1407d6320(void *);
struct E { char p[0x68]; int a, b, c; };
void sub_1407d63b0(void *x, char *s)
{
    sub_140175490(s, 0xb8);
    *(struct E **)(s + 0x18) = (struct E *)sub_1401757a0(0x90, 4, 0, 1);
    *(int *)(s + 0x14) = 0x90;
    sub_1407d6320(s + 0x60);
    *(float *)(s + 0xac) = 1.0f;
    (*(struct E **)(s + 0x18))->a = -1;
    (*(struct E **)(s + 0x18))->b = -1;
    (*(struct E **)(s + 0x18))->c = -1;
}
