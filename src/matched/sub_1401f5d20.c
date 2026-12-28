extern int g_141426370;

int *sub_1401f5d20(int *stack, int *out)
{
    if (!*stack) *out = g_141426370;
    else {
        --*stack;
        *out = stack[*stack + 1];
    }
    return out;
}
