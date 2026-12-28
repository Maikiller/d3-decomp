extern char *state;
char *sub_1401a7800(void *, int);
int sub_1401a7940(int id)
{
    ++sub_1401a7800(*(void **)(state + 0x44d0), (unsigned short)id)[7];
    return id;
}
