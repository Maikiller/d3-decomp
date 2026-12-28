extern char lock[], init[];
extern int (*proc)(void *);
extern void sub_140120240(void *, void *, void *);
void * f(void *a) {
    sub_140120240(lock, init, 0);
    return proc(a) ? a : 0;
}
