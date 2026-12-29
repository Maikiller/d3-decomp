extern unsigned *sub_1404e0990(void *);
unsigned sub_1404e07d0(void *p)
{
    unsigned *a = sub_1404e0990(p);
    if (a) {
        unsigned last = a[2], first = a[1];
        return last < first ? 0 : last - first;
    }
    return 0;
}
