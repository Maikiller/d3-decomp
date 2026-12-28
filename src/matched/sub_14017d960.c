extern int sub_14017d940(int);
unsigned sub_14017d960(int value)
{
    if (!value) return 0;
    return 1u << sub_14017d940(value);
}
