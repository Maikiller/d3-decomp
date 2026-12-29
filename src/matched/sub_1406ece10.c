extern const float g_140fce4fc;
int sub_1406ece50(void);
char *sub_1406ece70(int);
float sub_1406ece10(void) {
    int i = sub_1406ece50();
    if (i >= 1) {
        char *p = sub_1406ece70(i);
        if (p) return *(float *)(p + 0x4);
    }
    return g_140fce4fc;
}
