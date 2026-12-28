extern void sub_140667660(void *);
void f(char *a, char *end) {
    while (a != end) {
        sub_140667660(a);
        a += 32;
    }
}
