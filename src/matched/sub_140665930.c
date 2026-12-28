extern char g_1410748b8[];
int sub_140170f40(int, int, int);
void sub_140170df0(int, int, int, const char *, ...);
void sub_140665930(int *p, int *status)
{
    int error = *status;
    if (error && sub_140170f40(3, 3, 0))
        sub_140170df0(3, 3, 0, g_1410748b8, error, *p);
}
