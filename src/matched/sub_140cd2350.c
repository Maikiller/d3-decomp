extern "C" {
extern char *g_1414150b0;
extern char g_1411987b0;
void sub_140c7a7e0(void *, void *, const char *, int);
int sub_140cd2350(char **self)
{
    char *o = *self;
    if (*(void **)(o + 0xc220)) {
        sub_140c7a7e0(*(void **)(g_1414150b0 + 0xd8), *(void **)(o + 0xc220), &g_1411987b0, 0x324);
        *(__int64 *)(o + 0xc220) = 0;
    }
    return 0;
}
}
