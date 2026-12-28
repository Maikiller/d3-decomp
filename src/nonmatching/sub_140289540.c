extern void * sub_14049e7c0(char *);
extern void sub_140520690(char *, int, void *, int);
extern void sub_14020be40(char *);
extern void sub_140289520(void);
extern char g_14103d688;

void sub_140289540(int value)
{
    if (value) {
        char temp[32];
        sub_140520690(&g_14103d688, value, sub_14049e7c0(temp), 0);
        sub_14020be40(temp);
    }
    sub_140289520();
}
