typedef struct { __int64 data[4]; } Value;
extern int sub_1404a7a90(char *);
extern void sub_1404a7430(char *, Value *);
extern void sub_1404d2da0(int, Value *);
void sub_1404d2e40(char *p)
{
    if (sub_1404a7a90(p + 0x12c)) {
        Value value;
        sub_1404a7430(p + 0x12c, &value);
        sub_1404d2da0(*(int *)p, &value);
    }
}
