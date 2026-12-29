int *sub_1401757a0(int, int, int, int);
extern int *g_14167d980;
void sub_1403dfcb0(void) {
    int *p = g_14167d980 = sub_1401757a0(0x80c, 4, 0, 1);
    *p = -1;
    *(int*)((char*)p+0x808) = -1;
}
