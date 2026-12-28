void sub_1409268e0(void *);
void cleanup(void *);

extern "C" void sub_140926960(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1409268e0(p);
}
