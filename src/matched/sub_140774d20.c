extern void sub_1401756f0(void *, int);

void sub_140774d20(void *p) {
    sub_1401756f0( *(void * *)((char *)p + 0x2a0), 0);
    *(void * *)((char *)p + 0x2a0) = 0;
    sub_1401756f0( *(void * *)((char *)p + 0x2b0), 0);
    *(void * *)((char *)p + 0x2b0) = 0;
}
