extern int g_14167d9b8;
extern int g_14167d9bc;
extern int g_14167d9c0;
extern char g_1415efdb0;
extern void sub_1401e1af0(void *, int);
extern void sub_1403eb660(void);
extern void sub_1403eac70(void);

void sub_1403ebc60(int a, int b, int c) {
    g_14167d9b8 = a;
    g_14167d9bc = b;
    g_14167d9c0 = c;
    sub_1401e1af0(&g_1415efdb0, 1);
    sub_1403eb660();
    sub_1403eac70();
}
