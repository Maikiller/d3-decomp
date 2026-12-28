struct sub_14049e7c0 {
    char data[32];
    sub_14049e7c0();
    ~sub_14049e7c0();
};
extern char sub_14103d688;
extern void sub_140520690(void *, int, sub_14049e7c0 *, int);
extern void sub_140289520(void);

void sub_140289540(int id)
{
    if (id)
        sub_140520690(&sub_14103d688, id, &sub_14049e7c0(), 0);
    else
        sub_140289520();
}
