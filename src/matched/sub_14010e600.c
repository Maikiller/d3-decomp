typedef struct { int a; int b; } S;
S *sub_140172770(void);
int sub_1401741e0(int);
void sub_14019e0b0(int);
int sub_14010e600(void)
{
    int v = sub_140172770()->b;
    if (v < 10 && v != 0) {
        sub_14019e0b0(sub_1401741e0(v));
        return 0;
    }
    return 1;
}
