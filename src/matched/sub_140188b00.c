extern float f_140fd1b3c, f_140fd1b40;
unsigned int sub_140189c10(void *p);
void sub_140188b00(float *out, char *p, void *r)
{
    if (p[0x30] & 0x10) {
        float a = *(float *)(p + 0x20);
        float b = *(float *)(p + 0x28);
        *out = (float)sub_140189c10(r) * f_140fd1b3c * a * (b - a);
    } else {
        *out = (float)sub_140189c10(r) * f_140fd1b40;
    }
}
