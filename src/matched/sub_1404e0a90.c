extern char* g_1416f5250;
extern int* sub_1401757a0(int, int, int, int);

void sub_1404e0a90(void) {
    char *p = g_1416f5250;
    int *v = sub_1401757a0(4, 4, 0, 1);
    *(int **)(p + 0xad8) = v;
    *v = -1;
}
