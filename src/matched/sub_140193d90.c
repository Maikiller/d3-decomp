char *sub_14019f5f0(void *);

float *sub_140193d90(void *self, float *out) {
    char *p = sub_14019f5f0(self);
    float x = *(float *)(p + 0x9c);
    out[0] = x;
    out[1] = 0;
    out[2] = x;
    out[3] = 0;
    return out;
}
