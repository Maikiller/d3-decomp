extern void sub_1403c0f40(char *, void *);

void sub_140288170(char *self, char *src)
{
    void *old = *(void **)(self + 0xcb8);
    sub_1403c0f40(self, 0);
    (*(void (***)(char *, void *, int))self)[36](self, src, 0);
    sub_1403c0f40(self, old);
}
