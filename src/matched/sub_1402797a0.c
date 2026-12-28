extern char * sub_14073ee90(int, unsigned);
extern int sub_1403eb1f0(int, unsigned);

int sub_1402797a0(int value, unsigned kind)
{
    if (kind - 18 <= 1) {
        char *p = sub_14073ee90(value, kind);
        return p ? *(int *)(p + 0xb274) : -1;
    }
    if (kind - 21 <= 13)
        return sub_1403eb1f0(value, kind);
    return value;
}
