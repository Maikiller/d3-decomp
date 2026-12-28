int sub_1401c9df0(void);
void sub_1401c9d20(int);
char *sub_1403a1270(void);
void sub_1403a3ca0(void*);
void sub_1404b1d70(void);
void sub_14035cf60(int);
int sub_1401c9b30(void);
void sub_1404144d0(float, int);
void sub_14071db70(void);
void sub_1401c4310(int a, float b)
{
    if (a == 0xe && !sub_1401c9df0()) return;
    sub_1401c9d20(2);
    sub_1401c9d20(4);
    sub_1403a3ca0(*(void**)(sub_1403a1270() + 0x20));
    sub_1404b1d70();
    sub_14035cf60(1);
    if (!sub_1401c9b30() && a != 0xf) {
        if (!(b >= 0.000001f)) b = 0.16666667f;
        sub_1404144d0(b, a == 8);
    }
    sub_14071db70();
}
