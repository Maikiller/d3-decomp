typedef struct { void *ptr; int mode; } State;
extern State *sub_14166ef40;

int sub_1402d5d30(void)
{
    return sub_14166ef40 ? sub_14166ef40->mode : 0;
}
