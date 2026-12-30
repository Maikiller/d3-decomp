extern int sub_1407363a0(char *);
extern void *sub_140736320(void);
extern void sub_1407353f0(void *);
void sub_140735080(char *p) {
    if (sub_1407363a0(p) != -1) {
        void *v = sub_140736320();
        *(void **)(p + 0x148) = v;
        sub_1407353f0(v);
    } else {
        *(void **)(p + 0x148) = 0;
    }
}
