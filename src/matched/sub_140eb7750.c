extern "C" __declspec(dllimport) void g_140fc1a10(void *);
struct H { void *p; ~H() { if (p) { g_140fc1a10(p); p = 0; } } };
struct sub_140eb7750 { H h; ~sub_140eb7750(); };
sub_140eb7750::~sub_140eb7750() {}
