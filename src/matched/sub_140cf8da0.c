extern char *g_1414150b0;
extern const char g_1411b89a0[];
void sub_140c7a7e0(void *, void *, const char *, int);
int sub_140cf8da0(char *p)
{
    void **slot = (void **)(p + 0x1f0);
    if (*slot) {
        sub_140c7a7e0(*(void **)(g_1414150b0 + 0xd8), *slot, g_1411b89a0, 0x2ab);
        *slot = 0;
    }
    return 0;
}
