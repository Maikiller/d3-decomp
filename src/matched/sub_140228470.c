extern int sub_1403c04c0(char *);
extern int sub_140214e70(char *);
extern void sub_1402259f0(char *);

void sub_140228470(char *self, void **src)
{
    if (sub_1403c04c0(self) && sub_140214e70(self + 0xd10) && *src == *(void **)(self + 0xd70)) {
        sub_1402259f0(self);
    }
}
