extern char *state;
char *sub_14018e830(void);
int sub_140190820(void)
{
    return (*state & 128) || !(*sub_14018e830() & 4);
}
