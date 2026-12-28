typedef struct Stream Stream;
struct Stream { unsigned char (**table)(Stream *, void *, unsigned); };
unsigned __int64 sub_1408caf40(void *data, unsigned __int64 size, unsigned __int64 count, Stream *stream)
{
    if (stream->table[10](stream, data, (unsigned)(size * count)))
        return size * count;
    return 0;
}
