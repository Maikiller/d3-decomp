struct R { R(const R &); ~R(); char d[0x10]; };
struct G { R sub_14017a480(); };
extern "C" G g_1416f2f70;
struct O { R sub_1406e8ff0(); };
R sub_1406e8ff0() { return g_1416f2f70.sub_14017a480(); }
