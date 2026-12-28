extern void (*finish)(void);
int f(void ***a, void ***b) {
    ((void (*)(void *))(*b)[2])(b);
    ((void (*)(void *))(*a)[2])(a);
    finish();
    return 0;
}
