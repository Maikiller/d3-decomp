struct Y { char b[0x230]; ~Y(); };
extern Y sub_140546a40(void);
extern void sub_1402e4790(void *a, const Y &y);
extern char *qword_14166ef80;

void sub_1402ea6b0(void)
{
    if (qword_14166ef80) {
        sub_1402e4790(qword_14166ef80 + 0x110, sub_140546a40());
        char *g = qword_14166ef80;
        *(__int64 *)(g + 0x340) = 0;
        *(int *)(g + 0x10c) = 0;
        *(int *)(g + 0x108) = -1;
        *(__int64 *)(g + 0xf8) = 0;
    }
}
