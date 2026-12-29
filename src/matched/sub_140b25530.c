typedef void *(*Get)(void *);
typedef void (*Set)(void *, unsigned char);

void sub_140b25530(char *p, unsigned char value)
{
    char **obj = *(char ***)(p + 0x108);
    char **q = (*(Get *)(*obj + 0x110))(obj);
    (*(Set *)(*q + 0x40))(q, value);
}
