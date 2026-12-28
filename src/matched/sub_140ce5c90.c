extern int sub_140d0cc00(void *, void *, int);

int sub_140ce5c90(void *unused, void *arg, char *p)
{
    return sub_140d0cc00(*(void **)(p + 0x190), arg, 0) != 0;
}
