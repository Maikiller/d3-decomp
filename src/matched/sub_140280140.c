extern void * sub_140197f80(char *);
extern int sub_1405149d0(void *);
extern void sub_140514d10(void *, int, int);
extern char g_1414ea2d0;

void sub_140280140(void)
{
    void *p = sub_140197f80(&g_1414ea2d0);
    int state = sub_1405149d0(p);
    sub_140514d10(p, !state, 0);
    sub_140514d10(p, state, 0);
}
