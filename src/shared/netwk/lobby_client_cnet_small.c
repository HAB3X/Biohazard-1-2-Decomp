/* Small functions of this part of netwk, m2c drafts cleaned up until byte-identical (map/online-map.csv: capcom, lobby client (cnet)). */
#include "mh1/lbnet.h"


int func_00556880();
int __cnet_SendSet_LoginFinish();
int __cnet_SendSet_TelephoneNumber();
int func_00714A40();
int __cnet_SendSet_ChatMessage();

s32 cnLBS_Answer_LoginWarningMessage(void) {
    func_00556880();
    return 0;
}

s32 cnLBS_Send_LoginFinish(void) {
    __cnet_SendSet_LoginFinish();
    return 0;
}

void _cnet_RecvFromLbs_RequestTelephoneNumber(void) {
    __cnet_SendSet_TelephoneNumber();
}

void _cnet_RecvFromLbs_RequestPersonalDataRegist(void) {

}

s32 func_005597A0(u16 *arg0) {
    *arg0 = CNET_F1(u16, 0x488C);
    return 0;
}

s32 func_00559E90(u16 *arg0) {
    *arg0 = CNET_F1(u16, 0x488E);
    return 0;
}

s32 func_0055A630(u16 *arg0) {
    *arg0 = CNET_F1(u16, 0x4890);
    return 0;
}

s32 cnetGet_Room_LastRecvNumber(u16 *arg0) {
    *arg0 = CNET_F1(u16, 0x90F8);
    return 0;
}

void func_0055C570(void) {

}

void func_0055C580(void) {

}

s32 cnLBS_Get_AllocationProgressCount(u16 *arg0) {
    *arg0 = CNET_F1(u16, 0x1032);
    return 0;
}

s32 func_0055EC90(u16 *arg0) {
    *arg0 = CNET_F1(u16, 0x32706);
    return 0;
}

void _cnet_RecvFromLbs_NoticePatchFooter(void) {

}

void _cnet_RecvFromLbs_RequestRegurationVersion(void) {

}

void _cnet_RecvFromLbs_NoticeRegurationAddress(void) {

}

void _cnet_RecvFromLbs_AnswerRegurationData(void) {
    func_00714A40();
}

void func_00560AE0(void) {

}

void func_00560AF0(void) {
    __cnet_SendSet_ChatMessage();
}

void func_00560F80(void) {

}
