extern char* g_1416c5bd0;
extern void *sub_1401ba3b0(void);
extern void sub_140431640(void *);
extern void sub_140435a70(int);

void sub_140436600(void) {
    if (g_1416c5bd0) {
        *(int *)(g_1416c5bd0 + 0x8) = 1;
        sub_140431640(sub_1401ba3b0());
        sub_140435a70(0);
    }
}
