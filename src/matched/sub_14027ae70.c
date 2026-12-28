extern int sub_1402763e0(int);
extern void sub_14077b860(int, int);

int sub_14027ae70(void *unused, char *src, int value)
{
    if (src) {
        int id = sub_1402763e0(*(int *)(src + 0x130));
        sub_14077b860(value, id);
        return id;
    }
    return -1;
}
