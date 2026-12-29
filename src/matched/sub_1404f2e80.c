extern void sub_1404f4690(void *, char *, int, int, void *);
extern void sub_1404f4120(void *, char *, int, int, void *);
void sub_1404f2e80(char *p, void *ctx, int a, int b, void *c) {
    if (!*(void * *)(p + 0x1c8)) sub_1404f4690(ctx, p, a, b, c);
    else sub_1404f4120(ctx, p, a, b, c);
}
