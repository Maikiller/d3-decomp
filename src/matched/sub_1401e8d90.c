extern void sub_1401e80c0(void *, float);
extern void sub_1401e8dd0(void *);

void sub_1401e8d90(char *p)
{
    if (!*(int *)(p + 0x47c)) {
        sub_1401e80c0(p, *(float *)(p + 0x478));
        sub_1401e8dd0(p);
    }
}
