extern int sub_1401c9cf0(void);
extern int sub_1401c9df0(void);
extern int sub_1401cb660(int);
extern void sub_1401cc3c0(void);
extern void sub_1403ca600(void);
extern void sub_1401ceba0(int);

void sub_1401c9e30(void)
{
    if (sub_1401c9cf0()) {
        if (sub_1401c9df0()) {
            if (!sub_1401cb660(1)) return;
            sub_1401cc3c0();
        } else {
            sub_1401ceba0(0);
        }
        sub_1403ca600();
    }
}
