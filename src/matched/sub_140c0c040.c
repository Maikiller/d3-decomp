extern void sub_140c0aec0(char *);
typedef void (*Callback)(void *, void *);
void sub_140c0c040(char *p) {
    sub_140c0aec0(p);
    {
        char **obj = *(char ***)(p + 0x18);
        (*(Callback *)(*obj + 0x38))(obj, *(void **)(p + 0x0));
    }
    {
        char **obj = *(char ***)(p + 0x18);
        (*(Callback *)(*obj + 0x38))(obj, *(void **)(p + 0x8));
    }
    {
        char **obj = *(char ***)(p + 0x18);
        (*(Callback *)(*obj + 0x38))(obj, *(void **)(p + 0x10));
    }
}
