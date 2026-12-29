void sub_140267010(void *);
void sub_1406db050(void *, char);
void sub_1406da5d0(void *, int);

void sub_1406da5a0(char *p)
{
    sub_140267010(p + 0x78);
    sub_1406db050(p, 1);
    sub_1406da5d0(p, 0);
}
