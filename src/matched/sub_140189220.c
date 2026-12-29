extern void sub_14017dbf0(void *,void *);
void sub_140189220(char *p, void *q, void *v) {
    sub_14017dbf0(p + 0x8, q);
    *(void **)p = v;
    *(int *)(p + 0x20) = 4;
}
