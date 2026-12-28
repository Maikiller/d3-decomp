extern int sub_1401575b0(void *);
bool f(void **a) {
    if (*a && !sub_1401575b0(*a)) *a = 0;
    return true;
}
