struct Args { int id; void *a, *b; };
extern void sub_1404a1ca0(char *, int, struct Args *);
void sub_1404a14b0(char *p, int id, void *a, void *b) {
    *(int *)(p + 0x15c) = 1;
    struct Args args = {id, a, b};
    sub_1404a1ca0(p + 0x1a8, 0, &args);
}
