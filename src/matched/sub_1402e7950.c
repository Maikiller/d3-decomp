extern void **g_14166ef78;
extern void *g_14107a158;
void **sub_14036fb10(void);
void sub_140373f40(void *, int, int, int);
void sub_1402e7950(void *value) {
    if (g_14166ef78 && value != g_14107a158) {
        *g_14166ef78 = value;
        sub_140373f40(*sub_14036fb10(), 2, 0, 0);
    }
}
