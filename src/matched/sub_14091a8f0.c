extern void sub_14091b000(void *);
void f(char *a, char *end) {
    while (a != end) {
        sub_14091b000(a);
        a += 200;
    }
}
