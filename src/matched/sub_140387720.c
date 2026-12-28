void sub_14017d7b0(float, float, void*, int, int, float);
void sub_1401754a0(void*, void*, int);
void sub_1403883b0(void*, int);
extern const float g_14104c1f8;
void sub_140387720(char* t, float g)
{
    if (t[0x5c] & 1) {
        sub_14017d7b0(g, 1.0f, t + 0xc00, 2, 0x100, g_14104c1f8);
        sub_1401754a0(t + 0xe00, t + 0xc00, 0x200);
        sub_1401754a0(t + 0x1000, t + 0xc00, 0x200);
        sub_1403883b0(t, 0);
    }
}
