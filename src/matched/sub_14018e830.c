extern char *state;
extern char fallback[];
char *sub_14018e830(void)
{
    return state ? state + 0x258 : fallback;
}
