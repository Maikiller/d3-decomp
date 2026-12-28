extern char *state;
char *sub_1401a7800(void *, int);
int sub_1401a94b0(int id)
{
    ++sub_1401a7800(*(void **)(state + 0x44c8), (unsigned short)id)[7];
    return id;
}
