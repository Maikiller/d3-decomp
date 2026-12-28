
void sub_1401ec9e0(char *p, float *xy)
{
    float delta[2];
    delta[0] = xy[0] - *(float *)(p + 0x498);
    delta[1] = xy[1] - *(float *)(p + 0x49c);
    (*(void (***)(void *, float *))p)[8](p, delta);
}
