extern const float k_141946a00;
int sub_140f43f20(float *p, float *o)
{
    union { float f; unsigned u; unsigned char b[4]; } x;
    int hi;
    x.f = *p;
    
    hi = x.b[3] & 0x7f;
    if ((((unsigned short *)p)[1] & 0x7f80) == 0x7f80) {
        x.b[3] = (unsigned char)hi;
        if (x.u == 0x7f800000) { *o = *p * k_141946a00; return 1; }
        *o = *p * *p;
        return 0;
    }
    return 0;
}
