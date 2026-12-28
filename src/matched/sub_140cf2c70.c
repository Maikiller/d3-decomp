extern void sub_140cefcc0(void *);
int sub_140cf2c70(char *p, float value) {
    *(float *)(p + 0x3c98) = value;
    sub_140cefcc0(p);
    return 0;
}
