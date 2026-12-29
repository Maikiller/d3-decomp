typedef unsigned __int64 Size;
char *sub_140175460(Size);
void sub_140175470(char *);

void sub_140159210(char *p, Size size)
{
    Size *length = (Size *)p;
    char **data = (char **)(p + 0x8);
    if (size <= 0x4000) {
        char *local = p + 0x10;
        if (*data != local) {
            Size count = *length < size ? *length : size;
            for (Size i = 0; i < count; ++i)
                local[i] = (*data)[i];
            sub_140175470(*data);
            *length = size;
            *data = local;
        } else
            *length = size;
    } else if (size != *length) {
        char *dest = sub_140175460(size);
        Size count = size;
        if (*length < count) count = *length;
        for (Size i = 0; i < count; ++i)
            dest[i] = (*data)[i];
        if (*data != p + 0x10)
            sub_140175470(*data);
        *length = size;
        *data = dest;
    } else
        *length = size;
}
