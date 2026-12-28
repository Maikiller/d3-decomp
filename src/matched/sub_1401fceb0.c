extern char *g_1416f5250;
extern void sub_140174030(void *, void *);
extern void sub_1401756f0(void *, int);

void sub_1401fceb0(void *p, int size)
{
    char *pool = *(char **)(*(char **)(g_1416f5250 + 0xb08) + 0xe58);
    if (size <= 40) {
        sub_140174030(pool, p);
        --*(int *)(pool + 48);
    } else {
        sub_1401756f0(p, 0);
        --*(int *)(pool + 56);
    }
}
