extern void *sub_140c7437a(void *, const void *, unsigned __int64);
void * f(char *a, char *b, char *end) {
    return sub_140c7437a(end - (b - a), a, b - a);
}
