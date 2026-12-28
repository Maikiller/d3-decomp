struct sub_1406e8020 { char data[0x20]; ~sub_1406e8020(); };
struct sub_140c15950 { ~sub_140c15950(); };
struct Member : sub_1406e8020 { ~Member() {} };
struct Object {
    void *owner;
    Member first;
    sub_140c15950 second;
};
extern "C" void sub_140de1980(Object *p) { p->~Object(); }
