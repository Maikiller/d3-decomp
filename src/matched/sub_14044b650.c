extern char *g_1416c5c40;
void sub_1404496f0(void), sub_14044a230(void), sub_14044ae90(void);

void sub_14044b650(int value)
{
    char *p = g_1416c5c40;
    if (p) {
        *(int *)(p + 0x248) = value;
        sub_1404496f0();
        sub_14044a230();
        sub_14044ae90();
    }
}
