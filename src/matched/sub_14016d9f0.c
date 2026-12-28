typedef void (*Callback)(void *, int);
void sub_14016d9f0(char *p, int amount)
{
    if (amount) {
        *(int *)(p + 0x32f64) += amount;
        (*(Callback *)(p + 0xb0))(*(void **)(p + 0xb8), amount);
    }
}
