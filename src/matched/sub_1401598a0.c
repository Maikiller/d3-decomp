extern bool sub_14014a090(void *);
extern void sub_140147700(void *);
extern void sub_140175470(void *, __int64);
bool f(void **a) {
    if (!a) return true;
    bool result = sub_14014a090(a);
    sub_140147700(a);
    sub_140175470(a, 8);
    return result;
}
