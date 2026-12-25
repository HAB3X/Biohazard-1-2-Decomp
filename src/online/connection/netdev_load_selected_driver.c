/* BOTH GAMES | online > connection > netdev_load_selected_driver.c */
/* Network devices: loads the driver for the selected device.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/netdev14.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "capcom/net_state.h"
#include "kernel.h"
#include "netdev_load_selected_driver_decls.h"


void module_load_00232F60();

/* DeviceLoadDriver: loads the driver programs the player's network device needs, before connecting.

   First it unloads the small program that was looking for USB devices. Then, by the kind of device:
     a telephone modem     its own driver (one of two makes), then the dial-up ("PPP") part and the modem helper of
                           the network program, and the link to the network program is started
     a network adaptor     the device glue program (the part that lets the network program use the adaptor), then
                           the parts that get an address from the network (DHCP) and that log in over the cable
                           (PPP); the line to the network program is started later, by DeviceLoadDriver2
     another dial-up device (ISDN adaptors and the like)  its own driver, then the same two parts as a modem
   It notes which kind was loaded (LoadedDeviceType): a modem for both the telephone modem and the other dial-up
   devices, as they connect the same way. It does nothing once the driver has been taken out again
   (Device_driver_rollbacked). The settings screens' hardware check (yn_hard_type_check) calls it; the player sees
   nothing. Out: always 1.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00233540
int DeviceLoadDriver(void) {
    int r;

    if (Device_driver_rollbacked != 0) {
        return 1;
    }
    /* Take the USB device searcher ("Capcom_USB_Device_Searcher") out of memory if it is there. The one-byte text
       passed to some programs below is empty: no arguments. */
    r = sceSifSearchModuleByName(lit_317_0036CDD0);
    if (0 <= r) {
        module_unload_00232D00(r);
    }
    switch (CurDevice->type) {
    case NET_DEV_MODEM:
        /* A telephone modem: its driver, the dial-up part, the modem helper, and the link. */
        switch (CurDevice->driver) {
        case NET_MODEM_CXTMDM:
            module_load_00232F60(INET_CXTMDM_LOCATION, 0, 0, 0, 0);
            break;
        case NET_MODEM_OSTMDM:
            module_load_00232F60(INET_OSTMDM_A_LOCATION, 0, 0, 0, 0);
            break;
        }
        module_load_00232F60(INET_AVEPPP_LOCATION, 1, lit_347_0036CE08, 0, 0);
        module_load_00232F60(INET_AVE_WRAPM_LOCATION, 0, 0, 0, 0);
        rpc_initialize();
        LoadedDeviceType = NET_DEV_MODEM;
        break;
    case NET_DEV_ETHERNET:
        /* A network adaptor: the device glue program, then the address (DHCP) and log-in (PPP) parts. */
        module_load_00232F60(INET_DEVGLUE_LOCATION, 1, lit_347_0036CE08, 0, 0);
        module_load_00232F60(INET_AVEDHCP_LOCATION, 0, 0, 0, 0);
        module_load_00232F60(INET_AVEPPP_LOCATION, 1, lit_347_0036CE08, 0, 0);
        LoadedDeviceType = NET_DEV_ETHERNET;
        break;
    case NET_DEV_PPP_OTHER:
        /* Another dial-up device: its own driver, then the same parts as a modem; it is noted as a modem. */
        switch (CurDevice->driver) {
        case NET_MODEM_OSTMDM:
            module_load_00232F60(INET_OSTMDM_A_LOCATION, 0, 0, 0, 0);
            break;
        default:
            module_load_00232F60(INET_DEVGLUE_LOCATION, 1, lit_347_0036CE08, 0, 0);
            switch (CurDevice->driver) {
            case NET_MODEM_ATERMAS:
                module_load_00232F60(INET_ATERMAS_LOCATION, 0, 0, 0, 0);
                break;
            case NET_MODEM_ATERMCS:
                module_load_00232F60(INET_ATERMCS_LOCATION, 0, 0, 0, 0);
                break;
            case NET_MODEM_MINIJPS2:
                module_load_00232F60(INET_MINIJPS2_LOCATION, 0, 0, 0, 0);
                break;
            }
            break;
        }
        module_load_00232F60(INET_AVEPPP_LOCATION, 1, lit_347_0036CE08, 0, 0);
        module_load_00232F60(INET_AVE_WRAPM_LOCATION, 0, 0, 0, 0);
        rpc_initialize();
        LoadedDeviceType = NET_DEV_MODEM;
        break;
    }
    return 1;
}
