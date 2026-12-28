extern int sub_1401c4820(float x);
void sub_14057d700(float s, unsigned char *p)
{
    p[0] = (unsigned char)sub_1401c4820(p[0] * s);
    p[1] = (unsigned char)sub_1401c4820(p[1] * s);
    p[2] = (unsigned char)sub_1401c4820(p[2] * s);
    p[3] = (unsigned char)sub_1401c4820(p[3] * s);
}
