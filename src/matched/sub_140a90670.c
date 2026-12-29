void sub_140a906a0(char *, void *);
void sub_14049f230(char *, char *);

void sub_140a90670(char *p, char *q)
{
    sub_140a906a0(p, *(void **)(q + 0x8));
    sub_14049f230(p + 0x10, q);
}
