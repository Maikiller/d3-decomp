extern char *g_14167d968;
extern char *g_1416f5250;
extern char g_1413efe20[];
int sub_1402729f0(void);
void sub_140273d60(int);
void sub_14026dc30(float);
int sub_140701fe0(int);
void sub_1403c8a20(int, void*);
void sub_14026d9b0(int);
void sub_1403db340(char *o)
{
    if (*(int*)(o + 8) != -1) {
        char *p;
        if (!sub_1402729f0()) {
            sub_140273d60(1);
            sub_14026dc30(1.0f);
        }
        p = g_14167d968;
        if (*(unsigned*)(p + 0x1ce0) > 0) {
            *(int*)(p + 0x1878) = *(int*)(g_1416f5250 + 0x54);
            sub_1403c8a20(sub_140701fe0(0xe1), g_1413efe20);
        }
        sub_14026d9b0(*(int*)(o + 8));
        *(int*)(g_14167d968 + 0x1ce0) = 0;
    }
}
