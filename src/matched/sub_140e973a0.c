extern "C" int sub_140e92c00(unsigned);
extern "C" int sub_140e973a0(char *p) {
 unsigned v = (*(unsigned(**)(void*))(p+0x1d8))(*(void**)(p+0x1e0));
 return (v&0xffff0000) || sub_140e92c00(v)<0;
}
