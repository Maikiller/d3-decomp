extern float f_140fe6818, f_140fd1ad8;
int sub_140d31de0(char *o, int n)
{
    int v = n >= 1 ? n : 1;
    float f;
    *(int *)(o + 0xc14) = v;
    f = (float)v * f_140fe6818 * *(float *)(o + 0xbf4);
    if (f >= f_140fd1ad8)
        *(int *)(o + 0x874) = (int)((float)*(int *)(*(char **)(o + 8) + 0x10) / f);
    return 0;
}
