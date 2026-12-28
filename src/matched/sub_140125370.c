typedef struct { float v[4]; } V4;
void sub_140125370(char *s, char *d)
{
    *(V4 *)(d + 0x210) = *(V4 *)(s + 4);
}
