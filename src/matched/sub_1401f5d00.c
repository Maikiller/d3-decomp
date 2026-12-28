extern int g_141426370;

int *sub_1401f5d00(int *stack)
{
    return *stack ? stack + (*stack - 1) + 1 : &g_141426370;
}
