char *sub_1404bf7d0(int);
char *sub_1407744b0(int id)
{
    if (id != -1) {
        char *p = sub_1404bf7d0(id);
        char *field = p + 0x8;
        if (!p)
            field = 0;
        return field;
    }
    return 0;
}
