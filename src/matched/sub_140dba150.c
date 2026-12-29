extern void sub_140175be0(void *);
extern void *memset(void *, int, unsigned __int64);
int sub_140dba150(void **p)
{
    if (p) {
        if (*p) sub_140175be0(*p);
        memset(p, 0, 0x20);
}
    return 0;
}
