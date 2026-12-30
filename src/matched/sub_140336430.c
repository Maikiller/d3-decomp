extern void **sub_14036fb10(void);
extern int sub_140372ce0(void *);
extern void sub_140334dd0(int);
void sub_140336430(unsigned char flag) {
    if (sub_140372ce0(*sub_14036fb10()) == 0xd) return;
    if (flag) sub_140334dd0(2);
    else sub_140334dd0(3);
}
