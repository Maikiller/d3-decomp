extern void sub_140124740(void);
extern char data[];
extern void *(*copy)(void *, char *, __int64);
void * f(void *dst, int size) {
    sub_140124740();
    return copy(dst, data, size);
}
