extern void sub_140c1cb10(void *);
void sub_140be3a20(char *p)
{
    char *a = *(char **)p;
    if (a && p[8]) {
        sub_140c1cb10(a + 0xd8);
        p[8] = 0;
    }
}
