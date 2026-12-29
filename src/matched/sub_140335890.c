int sub_140335d90(void);
extern char *g_14166f070;

void sub_140335890(void)
{
    int n = sub_140335d90();
    char *p = g_14166f070;
    if (p && *(int *)(p + 0x14) != n) {
        *(int *)(p + 0x14) = n;
        *(int *)(p + 0x18) = n != 0;
    }
}
