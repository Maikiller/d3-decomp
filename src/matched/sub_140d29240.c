extern int sub_140d28fd0(void *);

void sub_140d29240(char *p) {
    if (!sub_140d28fd0(p))
        *(float *)(p + 0x68) = -*(float *)(p + 0x64);
}
