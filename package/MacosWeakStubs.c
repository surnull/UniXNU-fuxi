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

volatile int native_appsync_lib_stage;
volatile int native_appsync_lib_status;
volatile int32_t native_audio_service[10];
volatile int32_t native_audio_stats[16];
volatile int32_t native_cam_pil_stats[8];
volatile int32_t native_camera_hw_stats[12];
volatile int32_t native_camera_stats[16];
volatile int32_t native_flash_stats[10];
volatile uint32_t native_gnss_loc_stats[6];
volatile int32_t native_h16_stats[16];
volatile int32_t native_haptics_stats[10];
volatile int32_t native_ipa_ap[16];
volatile int32_t native_ipa_complete[18];
volatile int32_t native_ipa_host[12];
volatile int32_t native_ipa_init[20];
volatile int32_t native_ipa_notify[12];
volatile int32_t native_ipa_publish[12];
volatile int32_t native_mic_capture[8];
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

void *fuxi_apple_h16_get_diag_ring(void) { return (void *)0; }
void fuxi_gnss_display_power(void) {}
void fuxi_m2m_probe(void) {}
uint32_t fuxi_modem_ipcc_id(void) { return 0; }
void fuxi_sensors_display_power(void) {}
uint64_t fuxi_surface_plane_height(void) { return 0; }
uint64_t fuxi_surface_plane_offset(void) { return 0; }
uint64_t fuxi_surface_plane_stride(void) { return 0; }
uint64_t fuxi_surface_plane_width(void) { return 0; }
void native_exit_trace(void) {}
void native_legacy_surface_device_lock(void) {}
void native_legacy_surface_device_unlock(void) {}
void *native_legacy_surface_lookup(void) { return (void *)0; }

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
