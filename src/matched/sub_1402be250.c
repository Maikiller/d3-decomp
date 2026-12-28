struct sub_14049e7c0 {
    char data[32];
    sub_14049e7c0();
    ~sub_14049e7c0();
};
struct Temp : sub_14049e7c0 {};
extern char sub_14103fc28;
extern void sub_140520690(void *, int, Temp *, int);

void sub_1402be250(int id)
{
    if (id)
        sub_140520690(&sub_14103fc28, id, &Temp(), 0);
}
