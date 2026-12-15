#include "pre_inc.h"

#include "bflib_enet.h"
#include "bflib_fmvids.h"
#include "bflib_netsession.h"
#include "bflib_sprite.h"
#include "bflib_video.h"
#include "config_spritecolors.h"
#include "creature_graphics.h"
#include "engine_arrays.h"
#include "engine_render.h"
#include "front_simple.h"
#include "frontend.h"
#include "gui_draw.h"
#include "api.h"
#include "custom_sprites.h"
#include "custom_zip.h"
#include "lua_base.h"
#include "lua_cfg_funcs.h"
#include "lua_triggers.h"
#include "net_holepunch.h"
#include "net_lan.h"
#include "net_main.h"
#include "net_matchmaking.h"
#include "net_portforward.h"
#include "sprites.h"

#include <cstdlib>
#include <cstring>

namespace {

TbPixel missing_sprite_data[16 * 16] = {};
const TbSprite missing_sprite = { missing_sprite_data, 16, 16 };

const TbSprite *available_sprite(const TbSpriteSheet *sheet, short index)
{
    if (index >= 0 && index < num_sprites(sheet)) {
        return get_sprite(sheet, index);
    }
    return &missing_sprite;
}

TbError unavailable_net_init(NetDropCallback)
{
    return Lb_FAIL;
}

void unavailable_net_void() {}
TbError unavailable_net_start(const char *, void *) { return Lb_FAIL; }
void unavailable_net_update(enum NetJoinRejection (*)(NetUserId *, enum NetConnectionRole)) {}
void unavailable_net_send(NetUserId, const char *, size_t) {}
void unavailable_net_send_all(const char *, size_t) {}
size_t unavailable_net_ready(NetUserId, unsigned) { return 0; }
size_t unavailable_net_peek(NetUserId, const char **buffer)
{
    if (buffer != nullptr) *buffer = nullptr;
    return 0;
}
size_t unavailable_net_read(NetUserId, char *, size_t) { return 0; }
void unavailable_net_drop(NetUserId, enum NetJoinRejection) {}
void unavailable_net_reassign(NetUserId, NetUserId) {}

} // namespace

extern "C" {

struct lua_State *Lvl_script = nullptr;
short bad_icon_id = 32767;
struct TbSpriteSheet *gui_panel_sprites = nullptr;
unsigned short td_to_fp_sprite_add[KEEPERSPRITE_ADD_NUM] = {};
unsigned short fp_to_td_sprite_add[KEEPERSPRITE_ADD_NUM] = {};
TbSpriteData keepersprite_add[KEEPERSPRITE_ADD_NUM] = {};
struct KeeperSprite creature_table_add[KEEPERSPRITE_ADD_NUM] = {};
static unsigned char wii_scratch[1024 * 1024] = {};
unsigned char *big_scratch = wii_scratch;

uint16_t enet_port = ENET_DEFAULT_PORT;
uint16_t external_ipv4_port = 0;
char external_ipv4_address[64] = {};
int skip_holepunch = 0;

struct TbNetworkSessionNameEntry lan_sessions[LAN_SESSIONS_MAX] = {};
int lan_session_count = 0;
struct TbNetworkSessionNameEntry matchmaking_sessions[MATCHMAKING_SESSIONS_MAX] = {};
TbBool matchmaking_enabled = false;
char matchmaking_ws_url[MATCHMAKING_URL_MAX] = {};
char matchmaking_ip_url[MATCHMAKING_URL_MAX] = {};
int matchmaking_session_count = 0;
char join_lobby_id[MATCHMAKING_ID_MAX] = {};

TbBool CheckLua(lua_State *, int, const char *) { return false; }
TbBool open_lua_script(LevelNumber) { return false; }
void close_lua_script(void) {}
TbBool execute_lua_code_from_console(const char *) { return false; }
TbBool execute_lua_code_from_script(const char *) { return false; }
char *lua_get_serialised_data(size_t *len)
{
    if (len != nullptr) *len = 0;
    return nullptr;
}
TbBool lua_set_serialised_data(const char *, size_t) { return false; }
void lua_set_random_seed(unsigned int) {}
void generate_lua_types_file(void) {}

FuncIdx get_function_idx(const char *, const struct NamedCommand *) { return 0; }
TbResult luafunc_magic_use_power(FuncIdx, PlayerNumber, PowerKind, unsigned short,
    MapSubtlCoord, MapSubtlCoord, struct Thing *, unsigned long)
{
    return Lb_FAIL;
}
short luafunc_crstate_func(FuncIdx, struct Thing *) { return 0; }
void luafunc_room_capacity_func(FuncIdx, struct Room *) {}
short luafunc_thing_update_func(FuncIdx, struct Thing *) { return 0; }
short luafunc_trap_activation_func(FuncIdx func_idx, struct Thing *, struct Thing *)
{
    (void)func_idx;
    return true;
}
short luafunc_shot_hit_thing_func(FuncIdx, struct Thing *, struct Thing *, struct Thing *,
    MapSubtlCoord, MapSubtlCoord)
{
    return 1;
}

void lua_on_chatmsg(PlayerNumber, const char *) {}
void lua_on_game_start(void) {}
void lua_on_game_tick(void) {}
void lua_on_game_save(void) {}
void lua_on_game_load(void) {}
void lua_on_power_cast(PlayerNumber, PowerKind, unsigned short, MapSubtlCoord, MapSubtlCoord, struct Thing *) {}
void lua_on_special_box_activate(PlayerNumber, struct Thing *) {}
void lua_on_dungeon_destroyed(PlayerNumber) {}
void lua_on_creature_death(struct Thing *) {}
void lua_on_creature_rebirth(struct Thing *) {}
void lua_on_creature_fell_into_abyss(struct Thing *) {}
void lua_on_trap_placed(struct Thing *) {}
void lua_on_object_destroyed(struct Thing *) {}
void lua_on_apply_damage_to_thing(struct Thing *, HitPoints, PlayerNumber) {}
void lua_on_level_up(struct Thing *) {}
TbBool lua_on_pick_up(struct Thing *, PlayerNumber) { return false; }
TbBool lua_on_creature_drop(struct Thing *, PlayerNumber, struct Coord3d *) { return false; }
void lua_on_creature_landed(struct Thing *, PlayerNumber) {}
void lua_on_slap(struct Thing *, PlayerNumber) {}
void lua_on_slab_kind_change(MapSlabCoord, MapSlabCoord, SlabKind) {}
void lua_on_slab_owner_change(MapSlabCoord, MapSlabCoord, PlayerNumber) {}
void lua_on_room_owner_change(struct Room *, PlayerNumber) {}
void lua_on_shot_hit(struct Thing *, struct Thing *, struct Thing *, MapSubtlCoord, MapSubtlCoord, bool) {}

void init_custom_sprites(LevelNumber) {}
void init_custom_campaign_sprites(const char *, const char *) {}
void show_ignored_fxdata_zip_messages(void) {}
void load_sprites_for_multi_front(LevelNumber) {}
int32_t get_anim_id(const char *name, struct ObjectConfigStats *)
{
    return name != nullptr ? static_cast<int32_t>(std::strtol(name, nullptr, 10)) : 0;
}
int32_t get_anim_id_(const char *name) { return get_anim_id(name, nullptr); }
int32_t get_icon_id(const char *name)
{
    if (name == nullptr) return bad_icon_id;
    const int32_t id = static_cast<int32_t>(std::strtol(name, nullptr, 10));
    return (id != 0 || std::strcmp(name, "0") == 0) ? id : bad_icon_id;
}
short get_ensign_id(const char *name)
{
    if (name == nullptr || *name == '\0') return -1;
    char *end = nullptr;
    const long id = std::strtol(name, &end, 10);
    return end != name && *end == '\0' && id >= 0 && id < 64 ? static_cast<short>(id) : -1;
}
struct TbSpriteSheet *load_custom_ensigns_into_sheet(struct TbSpriteSheet *sheet, const unsigned char *)
{
    return sheet;
}
const struct TbSprite *get_custom_ensign_sprite(struct TbSpriteSheet *, short, int) { return &missing_sprite; }
const struct TbSprite *get_button_sprite_for_player(short index, PlayerNumber player)
{
    return get_button_sprite(get_player_colored_button_sprite_idx(index, player));
}
const struct TbSprite *get_button_sprite(short index)
{
    return index < GUI_BUTTON_SPRITES_COUNT ? available_sprite(button_sprites, index) : &missing_sprite;
}
const struct TbSprite *get_frontend_sprite(short index) { return available_sprite(frontend_sprite, index); }
const struct TbSprite *get_new_icon_sprite(short) { return &missing_sprite; }
const struct TbSprite *get_panel_sprite(short index) { return available_sprite(gui_panel_sprites, index); }
struct TbSpriteSheet *load_custom_sheet_from_zip(const char *, const unsigned char *) { return nullptr; }
int is_custom_icon(short) { return false; }
int get_custom_icon_frame_count(short) { return 0; }
const struct LensOverlayData *get_lens_overlay_data(const char *) { return nullptr; }
const struct LensMistData *get_lens_mist_data(const char *) { return nullptr; }

int fastUnzLocateFile(unzFile, const char *, int) { return -1; }
int fastUnzConstructCache(unzFile) { return -1; }
int fastUnzClearCache(void) { return 0; }
TbBool read_map_zip_entry(LevelNumber, const char *, unsigned char **out_data, size_t *out_size)
{
    if (out_data != nullptr) *out_data = nullptr;
    if (out_size != nullptr) *out_size = 0;
    return false;
}

TbBool play_smk(const char *, int) { return false; }
short anim_stop(void) { return 0; }
short anim_record(void) { return 0; }
TbBool anim_record_frame(unsigned char *, unsigned char *) { return false; }

struct NetSP *InitEnetSP(void)
{
    static struct NetSP unavailable = {
        unavailable_net_init,
        unavailable_net_void,
        unavailable_net_void,
        unavailable_net_start,
        unavailable_net_start,
        unavailable_net_update,
        unavailable_net_send,
        unavailable_net_send,
        unavailable_net_send_all,
        unavailable_net_ready,
        unavailable_net_peek,
        unavailable_net_read,
        unavailable_net_drop,
        unavailable_net_reassign,
    };
    return &unavailable;
}

uint32_t GetPing(int) { return 0; }
uint32_t GetPlayersPing(void) { return 0; }
uint32_t GetPingVariance(int) { return 0; }
unsigned int GetPacketLoss(int) { return 0; }
unsigned int GetClientDataInTransit(void) { return 0; }
int32_t GetResyncProgress(void) { return 0; }
unsigned int GetClientPacketsLost(void) { return 0; }
unsigned int GetUploadRateBytesPerSecond(void) { return 0; }
unsigned int GetDownloadRateBytesPerSecond(void) { return 0; }
int enet_matchmaking_host_update(void) { return -1; }
uint16_t enet_get_bound_port(void) { return 0; }
uint16_t enet_get_bound_ipv6_port(void) { return 0; }

uint16_t holepunch_stun_query(struct _ENetHost *, char *output_ip, size_t output_ip_buffer_size)
{
    if (output_ip != nullptr && output_ip_buffer_size > 0) output_ip[0] = '\0';
    return 0;
}
int holepunch_handle_packet(struct _ENetHost *, struct _ENetAddress *, size_t, int *received_mask)
{
    if (received_mask != nullptr) *received_mask = 0;
    return 0;
}
void holepunch_stun_keepalive(struct _ENetHost *) {}
void holepunch_punch_to(struct _ENetHost *, const struct _ENetAddress *) {}

void lan_host_start(uint16_t) {}
void lan_host_update(void) {}
void lan_service(void) {}
void lan_refresh_sessions(void)
{
    lan_session_count = 0;
    std::memset(lan_sessions, 0, sizeof(lan_sessions));
}
void lan_shutdown(void) { lan_session_count = 0; }

void matchmaking_set_server(const char *) { matchmaking_enabled = false; }
void matchmaking_connect_async(void) {}
int matchmaking_request_list(void) { return -1; }
void matchmaking_disconnect(enum NetSessionPhase) {}
void matchmaking_start_game(int, const char *) {}
void matchmaking_service(void) {}
void matchmaking_refresh_sessions(void)
{
    matchmaking_session_count = 0;
    std::memset(matchmaking_sessions, 0, sizeof(matchmaking_sessions));
}
int matchmaking_create(const char *, int, int, int) { return -1; }
int matchmaking_punch(const char *, const char *, int, int, PunchAddresses *output)
{
    if (output != nullptr) std::memset(output, 0, sizeof(*output));
    return -1;
}
int matchmaking_poll_punch(PunchAddresses *output)
{
    if (output != nullptr) std::memset(output, 0, sizeof(*output));
    return -1;
}

void port_forward_set_mapping(uint16_t) {}

int api_init_server(void) { return 0; }
void api_update_server(void) {}
void api_close_server(void) {}
void api_event(const char *) {}
void api_event_with_data(const char *, const struct ApiEventData *, size_t) {}

} // extern "C"
