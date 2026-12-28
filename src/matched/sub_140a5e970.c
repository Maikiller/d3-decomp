extern void sub_140a61a60(void *);
void f(char *a, char *end) {
    while (a != end) {
        sub_140a61a60(a);
        a += 32;
    }
}
