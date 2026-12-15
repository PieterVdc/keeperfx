#include "pre_inc.h"
#include "kfx/lense/LuaLensEffect.h"
#include "post_inc.h"

LuaLensEffect::LuaLensEffect(const char *lens_name, lua_State *lua_state)
    : LensEffect(LensEffectType::Custom, lens_name),
      m_lens_name(lens_name != nullptr ? lens_name : ""),
      m_lua_state(lua_state),
      m_draw_callback_ref(0),
      m_current_lens(-1)
{
}

LuaLensEffect::~LuaLensEffect() = default;

TbBool LuaLensEffect::Setup(long)
{
    return false;
}

void LuaLensEffect::Cleanup()
{
}

TbBool LuaLensEffect::Draw(LensRenderContext *)
{
    return false;
}

void LuaLensEffect::SetDrawCallback(int lua_ref)
{
    m_draw_callback_ref = lua_ref;
}

void LuaLensEffect::SetConfig(const LuaLensConfig &config)
{
    m_config = config;
}

void LuaLensEffect::SetParameter(const std::string &, double)
{
}

double LuaLensEffect::GetParameter(const std::string &) const
{
    return 0.0;
}
