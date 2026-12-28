extern void sub_140502610(void *);
void f(char *a, char *end) {
    while (a != end) {
        sub_140502610(a);
        a += 96;
    }
}
