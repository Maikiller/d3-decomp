struct sub_140264e30 { char data[16]; ~sub_140264e30(); };
struct Obj { char fields[0x30]; sub_140264e30 member; };
extern "C" void sub_14092ca60(Obj *p) { delete p; }
