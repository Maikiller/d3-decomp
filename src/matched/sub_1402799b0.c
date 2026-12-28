extern void sub_1401b3ff0(unsigned *, unsigned, unsigned);

void sub_1402799b0(unsigned *self, float *out)
{
    unsigned box[4];
    sub_1401b3ff0(box, self[0], self[1]);
    out[0] = (float)(box[2] - box[0]);
    out[1] = (float)(box[3] - box[1]);
}
