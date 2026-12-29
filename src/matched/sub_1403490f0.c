extern void *sub_14019f5d0(void);
extern int sub_140136270(void *);
extern void sub_14034d660(int, int, const char *, const char *);

void sub_1403490f0(void)
{
    sub_14034d660(0x3e, !sub_140136270(sub_14019f5d0()), "General:SoundEnabled", "General:SoundDisabled");
}
