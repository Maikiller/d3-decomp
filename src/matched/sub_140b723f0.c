extern __declspec(dllimport) void sub_140fc1a10(void *);

void sub_140b723f0(void *p)
{
    (*(__int64 *)((char *)p + 0x10)) = 0;
    *(short *)((char *)p + 0x30) = 0;
    (*(int *)((char *)p + 0x34)) = 0;
    if ((*(__int64 *)((char *)p + 0x28)) != -1) {
        sub_140fc1a10((*(void **)((char *)p + 0x28)));
        (*(__int64 *)((char *)p + 0x28)) = -1;
    }
}
