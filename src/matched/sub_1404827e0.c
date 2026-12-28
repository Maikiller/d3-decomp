extern void sub_1401ff980(void *);
void f(char *a, char *end) {
    while (a != end) {
        sub_1401ff980(a);
        a += 720;
    }
}
