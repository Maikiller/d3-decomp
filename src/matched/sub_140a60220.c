extern void sub_140a60200(void *, void *);
void sub_140a60220(char *a, char *b)
{
    sub_140a60200(a, b);
    sub_140a60200(a + 0x10, b + 0x10);
}
