typedef struct { void *ptr; int mode; } State;
extern State *sub_14166ef40;

void sub_1402d6760(void)
{
    if (sub_14166ef40) {
        sub_14166ef40->mode = 0;
        sub_14166ef40->ptr = 0;
    }
}
