extern void (*imp_140fc16f0)(void *);
void sub_1409f93b0(void **p)
{
    if (*p) {
        imp_140fc16f0(*p);
        *p = 0;
    }
}
