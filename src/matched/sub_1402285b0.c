extern int sub_1403c04c0(char *);
extern int sub_140214e80(char *);
extern void sub_1402259f0(char *);
extern void sub_1402293a0(char *);

void sub_1402285b0(char *self)
{
    if (sub_1403c04c0(self) && sub_140214e80(self + 0xd10)) {
        sub_1402259f0(self);
        sub_1402293a0(self);
    }
}
