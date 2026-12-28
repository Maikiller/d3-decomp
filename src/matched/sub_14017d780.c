extern int sub_14017d920(int);
extern int sub_14017d960(int);
int sub_14017d780(int value)
{
    if (sub_14017d920(value)) return value;
    return 2 * sub_14017d960(value);
}
