extern int sub_1401eb340(void *, void *);

int sub_1401f0520(char *p, char *q)
{
    if (p[0x4d0] & 8) {
        (*(void (***)(void *))p)[33](p);
        return 1;
    }
    return sub_1401eb340(p, q + 24) != 0;
}
