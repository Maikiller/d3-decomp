extern int sub_1407f2ae0(void *);
void sub_140731920(void *a, char *b, int *out)
{
    void *c = *(void **)(b + 0x18);
    if (!c) {
        *out = -1;
        return;
    }
    *out = sub_1407f2ae0(c);
}
