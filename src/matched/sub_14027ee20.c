void sub_14027ee40(void *);
void cleanup(void *);

extern "C" void sub_14027ee20(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14027ee40(p);
}
