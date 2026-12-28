void sub_140563b40(void *);
void cleanup(void *);

extern "C" void sub_140563b20(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140563b40(p);
}
