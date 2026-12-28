extern void * sub_1401983c0(char *);
extern char g_141522c40;

void sub_140294720(void)
{
    void *p = sub_1401983c0(&g_141522c40);
    (*(void (***)(void *, int))p)[9](p, 0);
}
