extern char *qword_1416f5250;
extern float f_14104d53c, f_141042120;
char *sub_1401c9910(void);
unsigned int sub_140189c10(char *p);
void sub_14039c810(char *o)
{
    float t = *(float *)(qword_1416f5250 + 0x60);
    float u;
    u = (float)sub_140189c10(sub_1401c9910() + 0x24) * f_14104d53c + f_141042120;
    if (t > u) {
        *(float *)(o + 0x10) = t - u;
    } else {
        *(float *)(o + 0x10) = 0.0f;
    }
    *(int *)(o + 0x14) = 0;
}
