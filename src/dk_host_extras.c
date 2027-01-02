#include "cyc_host_extras.h"
#include "cyc_mod.h"
#include <rl_achievements.h>
#include <rl_retroachievements.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef CYC_WITH_RECOMP_UI
#include "recomp_runtime_ui.h"
#include "cyc_ui.h"

static const char *const monitor_formats[] = { "4:3", "16:9", "21:9", "32:9" };
static const RecompRuntimeUiItem menu_items[] = {
    { "dk.monitor_format", "Display", "Monitor format",
      "Sets the window or fullscreen canvas. The game image keeps its selected aspect and the arcade bezel fills the extra space.",
      RECOMP_RUNTIME_UI_CHOICE, 0, 3, 1, monitor_formats, 4, NULL },
    { "ra.status", "Achievements", "Status", "RetroAchievements run in casual mode.",
      RECOMP_RUNTIME_UI_TEXT, 0, 0, 0, NULL, 0, NULL },
    { "ra.username", "Achievements", "Username", "Your RetroAchievements account name.",
      RECOMP_RUNTIME_UI_TEXT, 0, 0, 0, NULL, 0, NULL },
    { "ra.password", "Achievements", "Password", "Your RetroAchievements account password. Used only for sign-in, then cleared; never saved.",
      RECOMP_RUNTIME_UI_TEXT, 0, 0, 0, NULL, 0, NULL,
      RECOMP_RUNTIME_UI_ITEM_TEXT_PASSWORD },
    { "ra.signin", "Achievements", "Sign In", "Sign in to your RetroAchievements account.",
      RECOMP_RUNTIME_UI_ACTION, 0, 0, 0, NULL, 0, NULL },
    { "ra.signout", "Achievements", "Sign Out", "Forget the saved RetroAchievements sign-in.",
      RECOMP_RUNTIME_UI_ACTION, 0, 0, 0, NULL, 0, NULL },
    { "ra.list", "Achievements", "Set", "Shows the original Donkey Kong NES set when the selected ROM is recognized.",
      RECOMP_RUNTIME_UI_TEXT, 0, 0, 0, NULL, 0, NULL }
};

static char ra_username[96];
static char ra_password[128];
static char ra_status[192] = "Sign in to load the original achievement set.";
static char ra_list_summary[96] = "Waiting for RetroAchievements sign-in.";
static int ra_initialized;
static int ra_status_from_notice;
static time_t ra_last_idle_second;

typedef struct { unsigned total, unlocked; } RaListCount;
static void ra_count_achievement(const rl_ra_achievement_t *achievement, void *ud)
{
    RaListCount *count = (RaListCount *)ud;
    if (!achievement || !count) return;
    ++count->total;
    if (achievement->unlocked) ++count->unlocked;
}

static uint32_t read_nes_ram(uint32_t address, uint8_t *buffer, uint32_t count, void *ud)
{
    uint32_t i;
    (void)ud;
    if (!buffer || address >= 0x800u) return 0;
    if (count > 0x800u - address) count = 0x800u - address;
    for (i = 0; i < count; ++i) {
        uint8_t value;
        if (!cyc_mod_peek_ok((uint16_t)(address + i), &value)) return i;
        buffer[i] = value;
    }
    return count;
}

static void ra_notice(const rl_ra_notice_t *notice, void *ud)
{
    char body[256];
    (void)ud;
    if (!notice) return;
    ra_status_from_notice = 1;
    if (notice->kind == RL_RA_NOTICE_SIGNED_IN) {
        const char *user = rl_ra_user();
        if (user && user[0]) snprintf(ra_username, sizeof(ra_username), "%s", user);
    }
    if (notice->kind == RL_RA_NOTICE_UNLOCK) {
        snprintf(ra_status, sizeof(ra_status), "Unlocked: %s (+%u points)", notice->title, notice->points);
        snprintf(body, sizeof(body), "%s\n+%u points", notice->title, notice->points);
    } else if (notice->kind == RL_RA_NOTICE_GAME_READY) {
        snprintf(ra_status, sizeof(ra_status), "%s: %s (casual)", notice->title, notice->text);
        snprintf(body, sizeof(body), "%s", notice->text);
    } else if (notice->text && notice->text[0]) {
        snprintf(ra_status, sizeof(ra_status), "%s%s%s", notice->title,
                 notice->title[0] ? ": " : "", notice->text);
        snprintf(body, sizeof(body), "%s", notice->text);
    } else if (notice->title && notice->title[0]) {
        snprintf(ra_status, sizeof(ra_status), "%s", notice->title);
        snprintf(body, sizeof(body), "%s", notice->title);
    } else {
        snprintf(ra_status, sizeof(ra_status), "RetroAchievements status updated.");
        snprintf(body, sizeof(body), "%s", ra_status);
    }
    cyc_ui_set_toast("RetroAchievements", body);
}

static void ra_init(void)
{
    const char *data_dir, *rom_path;
    if (ra_initialized) return;
    ra_initialized = 1;
    rl_ach_set_info("DonkeyKongNES", "1.2.2");
    rl_ach_init("nes", read_nes_ram, NULL);
    data_dir = getenv("NESRECOMP_RA_DATA_DIR");
    if (data_dir && data_dir[0]) rl_ra_set_data_dir(data_dir);
    rl_ra_on_notice(ra_notice, NULL);
    if (!rl_ra_enable("DonkeyKongNES", "1.2.2")) {
        snprintf(ra_status, sizeof(ra_status), "RetroAchievements is unavailable in this build.");
        return;
    }
    rom_path = getenv("NESRECOMP_RA_ROM");
    if (rom_path && rom_path[0]) rl_ra_load_game_file(rom_path);
}

static int get_text(void *context, const RecompRuntimeUiItem *item, char *out, size_t size)
{
    const char *user;
    int status;
    (void)context;
    if (!item || !out || !size) return 0;
    status = rl_ra_status();
    if (!strcmp(item->key, "ra.status")) {
        if (ra_status_from_notice) snprintf(out, size, "%s", ra_status);
        else if (status == RL_RA_SIGNING_IN) snprintf(out, size, "Signing in to RetroAchievements...");
        else if (status == RL_RA_SIGNED_IN) snprintf(out, size, "Signed in as %s; loading achievement set...", rl_ra_user());
        else if (status == RL_RA_LOADING) snprintf(out, size, "Signed in as %s; checking achievement set...", rl_ra_user());
        else if (status == RL_RA_ACTIVE) snprintf(out, size, "Signed in as %s; achievements active (casual).", rl_ra_user());
        else if (status == RL_RA_NO_GAME) snprintf(out, size, "Signed in as %s; no achievement set matches this ROM.", rl_ra_user());
        else snprintf(out, size, "%s", ra_status);
    }
    else if (!strcmp(item->key, "ra.username")) {
        user = ra_username[0] ? ra_username : rl_ra_user();
        snprintf(out, size, "%s", user ? user : "");
    }
    /* Show only whether a password is present, never its characters. */
    else if (!strcmp(item->key, "ra.password"))
        snprintf(out, size, "%s", ra_password[0] ? "********" : "");
    else if (!strcmp(item->key, "ra.list")) {
        if (rl_ra_status() == RL_RA_ACTIVE) {
            RaListCount count = {0, 0};
            rl_ra_list(ra_count_achievement, &count);
            snprintf(ra_list_summary, sizeof(ra_list_summary),
                     "%u / %u unlocked (casual)", count.unlocked, count.total);
        } else if (rl_ra_status() == RL_RA_NO_GAME) {
            snprintf(ra_list_summary, sizeof(ra_list_summary), "No set for this ROM.");
        }
        snprintf(out, size, "%s", ra_list_summary);
        return 1;
    } else return 0;
    return 1;
}

static int set_text(void *context, const RecompRuntimeUiItem *item, const char *value)
{
    (void)context;
    if (!item || !value) return 0;
    if (!strcmp(item->key, "ra.username")) snprintf(ra_username, sizeof(ra_username), "%s", value);
    else if (!strcmp(item->key, "ra.password")) snprintf(ra_password, sizeof(ra_password), "%s", value);
    else return 0;
    return 1;
}

static int run_action(void *context, const RecompRuntimeUiItem *item)
{
    (void)context;
    if (!item) return 0;
    ra_init();
    if (!strcmp(item->key, "ra.signin")) {
        if (!ra_username[0] || !ra_password[0]) {
            snprintf(ra_status, sizeof(ra_status), "Enter your username and password first.");
            return 1;
        }
        rl_ra_login(ra_username, ra_password);
        memset(ra_password, 0, sizeof(ra_password));
        ra_status_from_notice = 0;
        snprintf(ra_status, sizeof(ra_status), "Signing in to RetroAchievements...");
    } else if (!strcmp(item->key, "ra.signout")) {
        rl_ra_logout();
        ra_status_from_notice = 0;
        ra_username[0] = '\0';
        snprintf(ra_status, sizeof(ra_status), "Signed out of RetroAchievements.");
    } else return 0;
    return 1;
}

static int is_enabled(void *context, const RecompRuntimeUiItem *item)
{
    (void)context;
    if (!item) return 0;
    if (!strcmp(item->key, "ra.signin")) return ra_password[0] != '\0' && ra_username[0] != '\0';
    if (!strcmp(item->key, "ra.signout")) return rl_ra_status() != RL_RA_OFF && rl_ra_status() != RL_RA_SIGNED_OUT;
    return 1;
}

static void ra_ui_idle(void *context)
{
    time_t now = time(NULL);
    (void)context;
    /* The menu pauses emulation. Pump asynchronous sign-in / unlock responses while it is open. */
    if (now != ra_last_idle_second) {
        ra_last_idle_second = now;
        rl_ra_idle();
    }
}

static void achievements_power_on(void *context)
{
    (void)context;
    ra_status_from_notice = 0;
    if (ra_initialized) rl_ra_reset();
    else ra_init();
}
static void achievements_frame_end(void *context) { (void)context; rl_ach_frame(); }

static int get_value(void *context, const RecompRuntimeUiItem *item, int *out)
{
    (void)context;
    if (!item || strcmp(item->key, "dk.monitor_format") || !out) return 0;
    *out = cyc_host_monitor_format();
    return 1;
}

static int set_value(void *context, const RecompRuntimeUiItem *item, int value)
{
    (void)context;
    return item && !strcmp(item->key, "dk.monitor_format") && cyc_host_set_monitor_format(value);
}

static const RecompRuntimeUiCallbacks menu_callbacks = {
    .get_value = get_value,
    .set_value = set_value,
    .run_action = run_action,
    .is_enabled = is_enabled,
    .get_text = get_text,
    .set_text = set_text
};
#endif

#ifdef CYC_WITH_RECOMP_UI
static const CycHostExtras extras = {
    .menu_items = menu_items,
    .menu_item_count = sizeof(menu_items) / sizeof(menu_items[0]),
    .menu_callbacks = &menu_callbacks,
    .power_on = achievements_power_on,
    .frame_end = achievements_frame_end,
    .ui_render = ra_ui_idle
};
#else
static const CycHostExtras extras = {0};
#endif

const CycHostExtras *cyc_host_extras(void) { return &extras; }
