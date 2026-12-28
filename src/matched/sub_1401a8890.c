extern char *state;
void *sub_1401a7900(void *, int);
int sub_1401a8890(int id)
{
    return sub_1401a7900(*(void **)(state + 0x44d0), id) != 0;
}
