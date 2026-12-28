float g(int*);
void sub_1401e24b0(int *in, float *out) {
    float s = 1024.0f / g(in);
    out[0] = (float)in[0] * s;
    out[1] = (float)in[1] * s;
}
