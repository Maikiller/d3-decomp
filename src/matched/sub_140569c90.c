extern void sub_14080f380(void *);
void f(char *a, char *end) {
    while (a != end) {
        sub_14080f380(a);
        a += 48;
    }
}
