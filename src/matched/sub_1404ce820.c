typedef struct { int id; char pad[0x44]; } E;
typedef struct { char pad[0x100]; unsigned int count; char pad2[0x1c]; E *data; } M;
#pragma code_seg(".aux")
#pragma code_seg()
E *sub_1404ce820(M *m, int h)
{
    if (h != -1 && (h & 0xffff) < m->count) {
        E *p = &m->data[(unsigned short)h];
        return p->id != h ? 0 : p;
    }
    return 0;
}
