extern void sub_1401756f0(void *, int);

void sub_140584c20(void *p) {
    sub_1401756f0( *(void * *)((char *)p + 0x30), 0);
    *(void * *)((char *)p + 0x30) = 0;
    sub_1401756f0( *(void * *)((char *)p + 0x78), 0);
    *(void * *)((char *)p + 0x78) = 0;
}
