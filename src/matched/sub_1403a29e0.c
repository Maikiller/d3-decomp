extern void sub_1403a3410(void *, void *);
int sub_1403a29e0(char *p, void *out)
{
    if (*(int *)(p + 0x30) != -1) {
        sub_1403a3410(out, p + 0x1b8);
        return 1;
}
    return 0;
}
