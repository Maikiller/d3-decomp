struct R { R(const R &); ~R(); char d[0x10]; };
struct G { R sub_14017a480(); };
extern "C" G g_1416f31f0;
struct O { R sub_1406e8f50(); };
R sub_1406e8f50() { return g_1416f31f0.sub_14017a480(); }
