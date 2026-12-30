extern char * g_14167d948;
int sub_1403c7c40(void);
void sub_1403c9980(int i, float value) {
    if (sub_1403c7c40())
        ((float *)(g_14167d948 + 0x70))[i] = value > 0.0f ? value : 0.0f;
}
