#define I(p,n) (*(int *)((char *)(p) + (n)))
extern char * g_14167d968;
extern char g_1413efe20[];
extern int sub_140701fe0(int);
extern void sub_1403c8a20(int,char *);
void sub_1403d9ee0(void) {
    if (!I(g_14167d968,0x1ef0)) {
        --I(g_14167d968,0x1efc);
        sub_1403c8a20(sub_140701fe0(0x12e),g_1413efe20);
    }
}
