// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpvinst.c */
/* Sofdec's video decoder hooks: the player reaches the MPEG-2 decoder only through these pointers. Source
   order follows the Digimon World 4 decomp's mpvinst.c; Outbreak's build has no IsDecodable hook.
   Words used here: the picture decoder (MPV) unpacks a movie's pictures; the MPEG-2 decoder (M2V) is the picture
   decoder's part for MPEG-2, the newer movie format.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

extern void (*mpvhook_fn_GetVersionStr)(void);
extern void (*m2vapi_Init)(void);
extern void (*m2vapi_Finish)(void);
extern void (*m2vapi_Create)(void);
extern void (*m2vapi_Destroy)(void);
extern void (*m2vapi_SetCond)(void);
extern void (*m2vapi_MbCbFn)(void);
extern void (*m2vapi_SetErrFunc)(void);
extern void (*m2vapi_GetErrInf)(void);
extern void (*m2vapi_DecodeFrm)(void);
extern void (*m2vapi_SkipFrm)(void);
extern void (*m2vapi_SetUsrSj)(void);
extern void (*m2vapi_SetPicUsrBuf)(void);
extern void (*m2vapi_GetPicUsr)(void);
extern void (*m2vapi_DecodePicAtr)(void);
extern void (*m2vapi_GetPicAtr)(void);
extern void (*m2vapi_GetBitRate)(void);
extern void (*m2vapi_GetVbvBufSiz)(void);
extern void (*m2vapi_GetLinkFlg)(void);
extern int mpvhook_installed;

void M2V_GetVersionStr(void);
void m2v_Init(void);
void M2V_Finish(void);
void M2V_Create(void);
void m2v_Destroy(void);
void m2v_SetCond(void);
void M2V_MbCbFn(void);
void m2v_SetErrFunc(void);
void m2v_GetErrInf(void);
void m2v_DecodeFrm(void);
void m2v_SkipFrm(void);
void set_M2V_user_data_callback_unchecked(void);
void set_M2V_user_data_buffer(void);
void get_M2V_user_data_buffer(void);
void m2v_DecodePicAtr(void);
void copy_M2V_pic_attributes_checked(void);
void m2v_GetBitRate(void);
void m2v_GetVbvBufSiz(void);
void m2v_GetLinkFlg(void);

/* Installs the MPEG-2 decoder: fills the picture decoder's table of 19 MPEG-2 jobs (start, stop, make a decoder, read
   a picture's headers and so on), putting in each place the MPEG-2 decoder's function for that job, and marks the
   table as filled. Runs once at start-up, from MPVM2V_Init, when the game gets its movie player ready.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
void mpv_InstallHooks(void) {
    mpvhook_fn_GetVersionStr = M2V_GetVersionStr;
    m2vapi_Init = m2v_Init;
    m2vapi_Finish = M2V_Finish;
    m2vapi_Create = M2V_Create;
    m2vapi_Destroy = m2v_Destroy;
    m2vapi_SetCond = m2v_SetCond;
    m2vapi_MbCbFn = M2V_MbCbFn;
    m2vapi_SetErrFunc = m2v_SetErrFunc;
    m2vapi_GetErrInf = m2v_GetErrInf;
    m2vapi_DecodeFrm = m2v_DecodeFrm;
    m2vapi_SkipFrm = m2v_SkipFrm;
    m2vapi_SetUsrSj = set_M2V_user_data_callback_unchecked;
    m2vapi_SetPicUsrBuf = set_M2V_user_data_buffer;
    m2vapi_GetPicUsr = get_M2V_user_data_buffer;
    m2vapi_DecodePicAtr = m2v_DecodePicAtr;
    m2vapi_GetPicAtr = copy_M2V_pic_attributes_checked;
    m2vapi_GetBitRate = m2v_GetBitRate;
    m2vapi_GetVbvBufSiz = m2v_GetVbvBufSiz;
    m2vapi_GetLinkFlg = m2v_GetLinkFlg;
    mpvhook_installed = 1;
}
