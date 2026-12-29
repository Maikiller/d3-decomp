extern int sub_140256050(int, int);
void sub_1403a5680(float *out, int *id, char *p, float value) {
    *out = value;
    if (sub_140256050(*(int *)(p + 0x4c), 2)) *id = *(int *)(p + 0x4c);
}
