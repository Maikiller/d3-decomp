extern char *state;
void *sub_1401a7900(void *, int);
int sub_1401a9c50(int id)
{
    return sub_1401a7900(*(void **)(state + 0x44c8), id) != 0;
}
