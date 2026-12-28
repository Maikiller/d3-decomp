void F1(void *a, void *b, char *buf);
void F2(void *a, char *buf, void *c);
void sub_1404ae7b0(void *a, void *b, void *c)
{
    char buf[0x60];
    F1(a, b, buf);
    F2(a, buf, c);
}
