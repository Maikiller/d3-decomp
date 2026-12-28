char *F1(char *p);
__int64 *F2(void);
__int64 *F3(void);
void F4(char *o);
void F5(char *o);
void sub_1405112b0(char *o)
{
    if (*(int *)(F1(o + 0x238) + 0x1cb8) == 0) {
        __int64 *a = F2();
        if (*a == *F3()) {
            F4(o);
            if (*(unsigned char *)(o + 0xc58) & 1) F5(o);
        }
    }
}
