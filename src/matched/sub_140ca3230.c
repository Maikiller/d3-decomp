extern "C" {
extern char *g_1414150b0;
extern char g_1411953f0;
void sub_140c7a280(void *, void *, const char *, int);
int sub_140ca3230(char **self)
{
    char *o = *self;
    if (*(void **)(o + 0x210)) {
        sub_140c7a280(*(void **)(g_1414150b0 + 0xd8), *(void **)(o + 0x210), &g_1411953f0, 0xe5);
        *(__int64 *)(o + 0x210) = 0;
    }
    return 0;
}
}
