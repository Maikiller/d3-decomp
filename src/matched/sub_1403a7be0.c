void sub_1401756f0(void *, int);
void sub_1403a7be0(void *obj) {
    void *state = *(void * *)((char *)obj + 0x188);
    if (state) {
        sub_1401756f0(*(void * *)((char *)state + 0x10), 0);
        *(void * *)((char *)state + 0x10) = 0;
        sub_1401756f0(*(void * *)((char *)state + 0x18), 0);
        *(void * *)((char *)state + 0x18) = 0;
    }
}
