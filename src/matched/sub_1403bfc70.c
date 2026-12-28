void F1(int a);
int F2(void);
int F3(void *o);
void F4(int a);
void F5(void *o);
typedef void (*CB)(void *);
void sub_1403bfc70(char *o)
{
    if (*(unsigned char *)(o + 0xc58) & 4) F1(1);
    if (F2()) {
        if (!F3(o)) {
            F4(0);
            F5(o);
        }
    }
    if (*(CB *)(o + 0xcc0)) (*(CB *)(o + 0xcc0))(o + 0x30);
}
