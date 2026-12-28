extern void sub_1401b3ff0(unsigned *, int, int);

void sub_1401eb9b0(int *p, float *out)
{
    unsigned rect[4];
    sub_1401b3ff0(rect, p[0x131], p[0x132]);
    out[0] = (float)(rect[2] - rect[0]);
    out[1] = (float)(rect[3] - rect[1]);
}
