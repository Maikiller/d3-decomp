extern float sub_1403ee280(void *, void *);

void *sub_1403ed4b0(char *p, void *data, float duration) {
    *(void **)p = data;
    float start = sub_1403ee280(p, data);
    *(float *)(p + 8) = start;
    *(float *)(p + 0xc) = start + duration;
    return p;
}
