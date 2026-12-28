struct Stream;
extern "C++" Stream &operator<<(Stream &, const char *);
extern "C" Stream *sub_140902e20(Stream &s, char **p)
{
    return &(s << "|" << p[0] << "=" << *(char **)p[1]);
}
