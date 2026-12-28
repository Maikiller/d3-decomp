extern bool sub_140127fe0(void *);
extern void sub_140129c50(void *);
extern char lock[];
extern void *ptr;
int f(void) {
    int ok = false;
    if (sub_140127fe0(lock)) {
        ok = ptr != 0;
        sub_140129c50(lock);
    }
    return ok;
}
