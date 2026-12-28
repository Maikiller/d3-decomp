extern void sub_14028c770(char *);
extern void sub_14028c750(char *);
extern char g_141643330[];

void sub_14028f900(unsigned value)
{
    if (value <= 10) {
        char *p = g_141643330 + 0x3f30 * (__int64)value;
        if (value >= 6)
            sub_14028c770(p + 0x208);
        else
            sub_14028c750(p + 0x34f8);
    }
}
