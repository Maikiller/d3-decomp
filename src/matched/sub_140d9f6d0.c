void sub_140d722e0(void *, void *);
void sub_140d9f6d0(void **p) {
    sub_140d722e0(*p, *(void **)((char *)p + 0x8));
    *(void **)((char *)p + 0x8) = 0;
}
