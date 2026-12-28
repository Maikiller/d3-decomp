extern void sub_14015d460(void *, int);
void f(char **a) {
    int index = *(int *)(a[1] + 60);
    if (index != -2 && *(void **)(a[1] + 144)) sub_14015d460(*(void **)(a[1] + 144), index);
}
