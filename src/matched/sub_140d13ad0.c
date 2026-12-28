extern "C" {
extern char *g_1414150b0;
extern char g_1411ba0a0;
void sub_140c7a7e0(void *, void *, const char *, int);
int sub_140d13ad0(char **self)
{
    char *o = *self;
    if (*(void **)(o + 0x228)) {
        sub_140c7a7e0(*(void **)(g_1414150b0 + 0xd8), *(void **)(o + 0x228), &g_1411ba0a0, 0xfb);
        *(__int64 *)(o + 0x228) = 0;
    }
    return 0;
}
}
