extern void sub_1401f05f0(void *, void *, void *, void *);

void sub_1401ecd50(char *p, void *value)
{
    sub_1401f05f0(p, p + 0xa14, p + 0xa1c, value);
    (*(void (***)(void *))p)[21](p);
}
