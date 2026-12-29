int sub_14016a7d0(void);
void sub_14010e980(void *, int);
extern char g_1413d8400[];
__declspec(noreturn) void sub_140c74368(void *, char *);

int sub_14016aab0(void *p)
{
    int result = sub_14016a7d0();
    if (!result)
        return result;
    {
        void *error;
        sub_14010e980(&error, result);
        sub_140c74368(&error, g_1413d8400);
    }
}
