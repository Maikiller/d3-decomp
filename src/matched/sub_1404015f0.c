int sub_140402e60(void);
void sub_140402cf0(void);
int sub_140403970(void);
void sub_140403860(void);
void sub_140402320(int);
extern char g_1414cefa0[];
void sub_140402fd0(void *);
void sub_1404015f0(void) {
    if (sub_140402e60()) {
        sub_140402cf0();
        return;
    }
    if (sub_140403970()) {
        sub_140403860();
        sub_140402320(-1);
    }
    sub_140402fd0(g_1414cefa0);
}
