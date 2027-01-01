/*
 * Safe no-op/zero definitions for weak-imported iOS-only symbols and disabled
 * Wi-Fi/Ethernet attach hooks when linking the macOS 27.3 (26C5035r) static
 * XNU kernel image. Apple's static linker (ld -static) does not leave
 * __attribute__((weak_import)) symbols unresolved.
 *
 * Compiled only when UNIXNU_XNU_TARGET == "macosx" by build-fuxi-touch-hid-27.py.
 */
#include <stdbool.h>
#include <stdint.h>

volatile int32_t native_mic_stats[16];
volatile int32_t native_modem_probe_stats[8];
volatile int32_t native_radio_status[4][8];
volatile int32_t native_sdx70_boot_stats[16];
volatile int32_t native_sdx70_power_stats[8];
volatile int native_staged_union_stage;
volatile int native_staged_union_status;
volatile uint32_t native_uvc_stats[8];
volatile int32_t native_xigua_bbfw[8];
volatile uint32_t native_xigua_control[20];
volatile uint32_t native_xigua_data[24];
volatile int32_t native_xigua_service[28];
volatile int32_t native_xigua_uim[12];
volatile uint32_t native_xigua_wan[32];
volatile uint32_t native_xigua_wan_irq[4];

int qcom_camera_dbg_cmd(void) { return -1; }
void qcom_camera_idle(void) {}
bool qcom_camera_jpeg_available(void) { return false; }
int qcom_camera_jpeg_encode(void) { return -1; }
void qcom_pmic_flash_set_display_power(void) {}
void qcom_pmic_flash_sleep_quiesce(void) {}
uint32_t qcom_qsh_gyro_status_text(void) { return 0; }
uint32_t qcom_qsh_sensors_status_text(void) { return 0; }
void sheng_audio_sleep_quiesce(void) {}
void sheng_audio_sleep_resume(void) {}

bool sheng_ethernet_awdl_attach(void) { return false; }
void *sheng_ethernet_awdl_ifnet(void) { return (void *)0; }
void sheng_ethernet_awdl_link(void) {}
bool sheng_ethernet_awdl_mac(void) { return false; }
void sheng_ethernet_awdl_post_event(void) {}
void *sheng_ethernet_ifnet(void) { return (void *)0; }
bool sheng_ethernet_wifi_attach(void) { return false; }
void sheng_ethernet_wifi_link(void) {}
unsigned sheng_receive_ethernet_batch(void) { return 0; }
void sheng_wifi_resume_output(void) {}

void unixnu_fairplay_pager_init(void) {}
