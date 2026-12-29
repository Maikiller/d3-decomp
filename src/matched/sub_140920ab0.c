typedef bool (*Check)(void *);
bool sub_140ad2470(char *);

bool sub_140920ab0(char *p)
{
    return sub_140ad2470(p) && (*(Check *)(*(char **)p + 0x20))(p);
}
