typedef struct { unsigned __int64 key; char pad[0x200]; } E;
E *sub_140193130(E *first, E *last, const unsigned __int64 *val)
{
    while (first != last && first->key != *val)
        ++first;
    return first;
}
