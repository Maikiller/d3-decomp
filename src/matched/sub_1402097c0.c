extern void sub_14020b330(char *);

void sub_1402097c0(char *first, char *end)
{
    for (;
    first != end;
    first += 128)
        sub_14020b330(first);
}
