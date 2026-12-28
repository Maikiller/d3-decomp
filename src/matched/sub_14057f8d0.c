/* Store each lane before reading the next lane; inputs and output may alias. */
void sub_14057f8d0(const float *a, const float *b, const float *t, float *out) {
    out[0] = (b[0] - a[0]) * t[0] + a[0];
    out[1] = (b[1] - a[1]) * t[1] + a[1];
    out[2] = (b[2] - a[2]) * t[2] + a[2];
}
