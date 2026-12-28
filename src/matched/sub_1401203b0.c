extern void *proc, *(*lookup)(void *, char *), *(*module)(char *);
extern char name[], symbol[];
void f(void) {
    proc = lookup(module(name), symbol);
}
