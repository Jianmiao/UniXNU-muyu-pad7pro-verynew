/* Weak/strong fallbacks for the muyu iPadOS 27 bring-up kernel.
 *
 * The pram log and diagnostic exporter (BootLog.c / BootDiagExport.c) name
 * optional board hooks.  A weak-only archive member is not pulled in by the
 * Mach-O archive resolver, so the hooks that are undefined in this snapshot
 * get plain strong definitions here; genuinely optional helpers stay weak.
 */
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

__attribute__((weak)) int boot_reset_probe(char *text, unsigned cap) { (void)text; (void)cap; return -1; }
__attribute__((weak)) int boot_reset_mark_bootloader(char *text, unsigned cap) { (void)text; (void)cap; return -1; }
__attribute__((weak)) int boot_reset_watchdog(uint32_t seconds, char *text, unsigned cap)
{ (void)seconds; (void)text; (void)cap; return -1; }
__attribute__((weak)) int boot_reset_bootloader(char *text, unsigned cap) { (void)text; (void)cap; return -1; }
__attribute__((weak)) uint64_t boot_diag_scan(uint64_t offset) { (void)offset; return 0; }
__attribute__((weak)) int boot_diag_stream(int (*emit)(const void *, uint32_t, void *), void *context)
{ (void)emit; (void)context; return -1; }

const char *boot_progress_tag(void) { return "muyu"; }
char boot_log_autoreset_text[200];
struct cs_ptime;
struct cs_ptime *boot_ptime_ring;
volatile uint32_t boot_ptime_count;
const char *boot_ptime_name(int pid) { (void)pid; return NULL; }
struct boot_user_stack;
void boot_user_stack_here(struct boot_user_stack *stack) { (void)stack; }
struct cs_rec;
struct cs_cpu;
struct cs_target { int pid; unsigned slide; uint64_t image, seen; char name[32]; };
struct cs_rec *boot_client_ring;
volatile uint32_t boot_client_count;
struct cs_target boot_client_targets[32];
volatile unsigned boot_client_target_count;
void boot_client_sampler_start(void) {}
struct cs_cpu *boot_cpu_ring;
volatile uint32_t boot_cpu_count;

/* This pinned core lacks the loader-memory release extension; keep the seed allocation. */
bool ml_static_mfree_prepare(uintptr_t address, uintptr_t bytes) { (void)address; (void)bytes; return false; }

/* Optional hooks referenced by ArmCpu idle / AKS / storage / diagnostic paths. */
volatile uint32_t native_external_display_active;
volatile uint32_t native_legacy_panel_off;
volatile uint32_t sheng_system_sleeping;
volatile uint32_t native_legacy_prepare_calls;
volatile uint32_t native_cpufreq_count;
struct cpufreq_rec;
struct cpufreq_rec *native_cpufreq_ring;
volatile uint32_t native_touch_report_count;
volatile uint64_t *native_touch_report_ring;
bool sheng_sched_has_active_gpu_render(void) { return false; }
int native_aks_per_user_not_found(void) { return 0; }
int native_aks_soft_screen_lock(void) { return 0; }
void native_aks_call_detail(uint32_t selector, uint32_t scalar_in_count, uint64_t scalar_in0, int32_t result)
{ (void)selector; (void)scalar_in_count; (void)scalar_in0; (void)result; }

/* The Wi-Fi probe module is omitted from the bring-up kernel to keep native
 * text inside the 24A446 prelink layout. BootLog.c (weak attribute references)
 * and LegacyDisplayProbe27 still name its counters and entry point; provide
 * zeroed counters and a no-op probe so the fileset link resolves. */
volatile uint32_t native_wifi_stats[29];
volatile uint32_t native_wifi_pmic[472];
volatile uint32_t native_wifi_ep[16];
volatile uint32_t native_wifi_pon[12];
volatile uint32_t native_wifi_cfg[32];
volatile uint32_t native_wifi_chip[16];
volatile uint32_t native_wifi_ldo[24];
volatile uint32_t native_wifi_mhi[16];
volatile uint32_t native_wifi_mhi_ms[8];
volatile uint32_t native_wifi_aspm[6];
char native_wifi_text[512][112];
volatile uint32_t native_wifi_text_n;
char native_wifi_note[128][112];
volatile uint32_t native_wifi_note_n;
struct nw_wifi_stats_like_stub { uint32_t stage, scans, frames, beacons, bss_seen; int last_err; };
struct nw_wifi_stats_like_stub nw_wifi_stats;
volatile uint64_t nw_wifi_where[4];
void sheng_wifi_probe(void) {}
/* QcomIris video probe objects are omitted from this bring-up build. */
void uke_video_probe(void) {}