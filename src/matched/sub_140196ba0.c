struct Obj {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void send(unsigned char, float *);
};
extern "C" char g_141482340[];
extern "C" int g_141470e38;
extern "C" Obj *sub_1401983c0(char *);
void sub_140196ba0(void) {
    g_141470e38 = 0;
    float value = 0.0f;
    sub_1401983c0(g_141482340)->send(0xff, &value);
}
