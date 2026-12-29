typedef void (*Send)(void *, void *);
void sub_140c65f20(void *, void *);
void sub_140c64c70(char *p, void *arg) {
    *(unsigned char *)(p + 0x24) = 0;
    sub_140c65f20(p, arg);
    void *obj = *(void **)(p + 0x8);
    (*(Send **)obj)[4](obj, arg);
}
