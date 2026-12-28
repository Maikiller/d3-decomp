extern int sub_1406e1660(void *);
void sub_140731020(void *a, char *b, int *out)
{
    void *c = *(void **)(b + 0x18);
    if (!c) {
        *out = -1;
        return;
    }
    *out = sub_1406e1660(c);
}
