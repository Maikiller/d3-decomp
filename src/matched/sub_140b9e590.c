extern "C" int sub_1409003b0(char *, long long, const char *, ...);
extern "C" long long sub_140b9e590(char *buf, long long size, const char *name, long long value, float rate)
{
    if (!(rate >= 1.0f))
        return sub_1409003b0(buf, size, "%s:%lld|ms|@%0.2f\n", name, value, rate);
    else
        return sub_1409003b0(buf, size, "%s:%lld|ms\n", name, value);
}
