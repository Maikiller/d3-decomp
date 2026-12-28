extern char lock[];
extern unsigned count;
extern void *items[];
extern void sub_1401204a0(void *);
extern void sub_1401204b0(void *);
void f(void **a) {
    sub_1401204a0(lock);
    items[count++] = a;
    sub_1401204b0(lock);
}
