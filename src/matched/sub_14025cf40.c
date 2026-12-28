extern int sub_140255040(int, int, int, int);
extern int sub_1402550c0(int, int, int, int);

int sub_14025cf40(void *unused, signed char *a, signed char *b, int *out)
{
    *out = sub_140255040(7, 0, *a, *b);
    return sub_1402550c0(7, 0, *a, *b);
}
