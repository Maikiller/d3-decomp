extern void sub_140b5b440(void *);
void f(char *a, char *end) {
    while (a != end) {
        sub_140b5b440(a);
        a += 16;
    }
}
