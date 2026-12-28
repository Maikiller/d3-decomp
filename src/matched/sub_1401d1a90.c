extern void *sub_1401d0ea0(int);
extern int sub_1404f9800(void *, void *, float *);

void sub_1401d1a90(void *p, float *out, int id)
{
    float pos[2];
    if (sub_1404f9800(sub_1401d0ea0(id), p, pos)) {
        out[0] = pos[0];
        out[1] = pos[1];
    }
}
