extern void sub_1405a6660(void *, float);

void sub_1405a6700(void *p) {
    sub_1405a6660( *(void * *)((char *)p + 0x8), *(float *)((char *)p + 0x3c));
    sub_1405a6660( *(void * *)((char *)p + 0x10), *(float *)((char *)p + 0x3c));
    sub_1405a6660( *(void * *)((char *)p + 0x18), *(float *)((char *)p + 0x3c));
    sub_1405a6660( *(void * *)((char *)p + 0x20), *(float *)((char *)p + 0x44));
}
