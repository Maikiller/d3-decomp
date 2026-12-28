extern int dword_14142639c;
extern void sub_1401756e0(void *p, int v, int n);
extern int sub_140701fe0(int n);
#define I(o) (*(int *)(s + (o)))
#define F(o) (*(float *)(s + (o)))
#define Q(o) (*(__int64 *)(s + (o)))

void sub_1407d6320(char *s)
{
    I(0) = dword_14142639c;
    sub_1401756e0(s, 0, 0x4c);
    F(4) = 0.5f;
    Q(0x30) = 0;
    F(8) = 3.5f;
    F(0x14) = 0.27f;
    F(0x18) = 0.12f;
    I(0x24) = -1;
    I(0x28) = -1;
    I(0x2c) = -1;
    I(0x38) = -1;
    I(0x3c) = -1;
    I(0x40) = sub_140701fe0(0xb1);
    I(0x44) = sub_140701fe0(0x97);
    I(0x48) = sub_140701fe0(0x97);
}
