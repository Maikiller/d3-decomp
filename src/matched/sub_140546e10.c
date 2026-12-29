typedef struct { int words[4]; } Value;
void sub_140548430(Value, Value, int, void *);

void sub_140546e10(Value *p, int index, void *out)
{
    sub_140548430(p[0], *(Value *)((char *)p + 0x10), index, out);
}
