void sub_14041a530(void);
void sub_14041a5b0(void);
int sub_140345620(void (*)(void));
void sub_140345600(void);
void sub_140415a70(void) {
    if (sub_140345620(sub_14041a530) || sub_140345620(sub_14041a5b0))
        sub_140345600();
}
