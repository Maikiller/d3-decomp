extern int g_14142639c, g_1413f6df8;
extern int sub_140701fe0(int);
#define D(o) (*(int *)(s + o))
#define F(o) (*(float *)(s + o))
#define Q(o) (*(__int64 *)(s + o))
void sub_14057ff70(char *s)
{
    D(0) = 0;
    D(4) = g_14142639c;
    Q(8) = 0;
    Q(0x10) = 0;
    D(0x18) = g_1413f6df8;
    F(0x1c) = 1.0f;
    F(0x20) = 1.0f;
    F(0x24) = 1.0f;
    Q(0x28) = -1;
    D(0x38) = sub_140701fe0(0xa4);
    D(0x3c) = sub_140701fe0(0xa5);
    D(0x40) = -1;
    F(0x30) = 45.0f;
    F(0x34) = 50.0f;
}
