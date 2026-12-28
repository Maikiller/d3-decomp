__int64 *sub_1401931d0(__int64 *first, __int64 *last, __int64 *dest)
{
    while (last != first)
        *--dest = *--last;
    return dest;
}
