struct Service {
    unsigned __int64 sub_1409fde90();
    unsigned __int64 sub_1409fde40();
};
extern "C" unsigned __int64 sub_1409fdd80(Service *p)
{
    return p->sub_1409fde90() + p->sub_1409fde40();
}
