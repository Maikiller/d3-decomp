typedef unsigned char u8;
extern u8 *sub_1406e6b60(void);
extern unsigned sub_1407d2fc0(void);
extern int sub_1406ee000(int);
extern u8 g_141400870[256];
int sub_1407d2c70(void) {
    if (sub_1406e6b60()[0x4] & 0x40)
        return 0x190;
    return sub_1406ee000(g_141400870[sub_1407d2fc0()]);
}
