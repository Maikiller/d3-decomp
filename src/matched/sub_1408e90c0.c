extern "C" char g_14111c988[];
extern "C" void sub_14056ae80(void *);
extern "C" void sub_140af6cf0(void *);
extern "C" void sub_140af5fe0(void *);
extern "C" void sub_1408e90c0(char *p)
{
    *(void **)p = g_14111c988;
    try { sub_14056ae80(p+0x30); }
    catch (...) { sub_140af6cf0(p+0x8); sub_140af5fe0(p); throw; }
    try { sub_140af6cf0(p+0x8); }
    catch (...) { sub_140af5fe0(p); throw; }
    sub_140af5fe0(p);
}
