extern void (*g_14140ee80)(void), (*g_14140ee88)(void);
void sub_140175bf0(void);
void sub_140175be0(void);
int sub_1401741e0(void);
void sub_14089dda0(int);

void sub_14089db00(void) {
    g_14140ee80 = sub_140175bf0;
    g_14140ee88 = sub_140175be0;
    sub_14089dda0(sub_1401741e0());
}
