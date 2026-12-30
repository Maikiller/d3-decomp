extern char * sub_14019f5d0(void);
extern int sub_14019f610(char *,unsigned __int64);
extern void sub_14034d660(int,int,const char *,const char *);
void sub_140349080(void) {
    char *config = sub_14019f5d0();
    int enabled = sub_14019f610(config,1);
    sub_14034d660(0x3f,!enabled,"General:MusicEnabled","General:MusicDisabled");
}
