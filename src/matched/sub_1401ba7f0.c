struct P { char pad[0x120]; char **blocks; char pad2[0x40]; int shift; };
union H { unsigned int v; unsigned short idx; };
char *sub_1401ba7f0(struct P *p, union H h)
{
    return p->blocks[(unsigned __int64)h.idx >> p->shift] + ((unsigned __int64)h.idx & ((1 << p->shift) - 1)) * 0x4f8;
}
