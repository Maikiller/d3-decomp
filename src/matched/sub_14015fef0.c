extern void sub_140175be0(void *);
void f(char *a, char *b) {
    if (b < a || b >= a + 300000) sub_140175be0(b);
}
