void sub_14018d6e0(void *, int, int);
void sub_140190790(void *, int);
void sub_1401b5ac0(char *self, int unused, int key, int value)
{
    if (*(unsigned *)(self + 28) > 1) sub_14018d6e0(self + 0x240, key, value);
    else sub_140190790(self + 0x240, value);
}
