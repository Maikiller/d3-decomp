extern int g_14183d8b0;
int sub_140d1fe00(void);

int sub_140ce1640(void)
{
    if (!g_14183d8b0) {
        int error = sub_140d1fe00();
        if (error)
            return error;
    }
    ++g_14183d8b0;
    return 0;
}
