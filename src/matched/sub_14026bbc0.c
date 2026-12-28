extern void sub_14026c330(char *);
extern void sub_140173530(char *);
extern void sub_14017fa50(char *, int);
extern void sub_140172f30(char *);

void sub_14026bbc0(char *self)
{
    sub_14026c330(self);
    sub_140173530(self + 72);
    sub_14017fa50(self + 16, 0);
    sub_140172f30(self + 32);
    *(void **)(self + 16) = 0;
}
