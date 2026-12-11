// Built instead of dante_renderer when DANTESINFERNO_NATIVE_RENDERER is OFF
// (e.g. Linux builds without DiligentCore). renderer=dante is unavailable: the
// game always renders with the rexgpu-xenos plugin, and the renderer entry
// points the app calls do nothing.

#include "renderer.h"
#include "renderer_config.h"
#include "ui_overlay.h"

#include <rex/cvar.h>
#include <rex/logging/macros.h>

REXCVAR_DEFINE_STRING(renderer, "xenos", "Graphics",
                      "Graphics system: only 'xenos' (the rexgpu-xenos plugin) is available; "
                      "this build has no native renderer");

namespace renderer {

void ConfigureSyncOnlyGpu() {
  // Runs before the app checks for renderer=dante, so a 'dante' left in the
  // config by the launcher falls back to the plugin instead of failing.
  if (rex::cvar::Query<std::string>("renderer") != "xenos") {
    REXLOG_WARN("renderer='{}' needs the native renderer, which this build does not have; "
                "using 'xenos'",
                rex::cvar::Query<std::string>("renderer"));
    rex::cvar::SetFlagByName("renderer", "xenos");
  }
}

bool Start(rex::ui::Window*, const std::filesystem::path&, std::string& error) {
  error = "This build was compiled without the native renderer (renderer=dante).";
  return false;
}

void Stop() {}

PrecompileStatus GetPrecompileStatus() { return {}; }

bool RunWhenPrecompiled(std::function<void()>) { return false; }

void SetButtonGlyphStyleSource(std::function<GlyphStyle()>) {}

void SetButtonGlyphBindingsSource(std::function<KeyBindings()>) {}

PresentCount PresentedFrames() { return {}; }

void SetOverlayFrameRequest(std::function<void()>) {}

std::unique_ptr<rex::ui::ImmediateTexture> OverlayDrawer::CreateTexture(
    uint32_t, uint32_t, rex::ui::ImmediateTextureFilter, bool, const uint8_t*) {
  return nullptr;
}
void OverlayDrawer::Begin(rex::ui::UIDrawContext&, float, float) {}
void OverlayDrawer::BeginDrawBatch(const rex::ui::ImmediateDrawBatch&) {}
void OverlayDrawer::Draw(const rex::ui::ImmediateDraw&) {}
void OverlayDrawer::End() {}
void OverlayDrawer::PublishEmpty() {}

}  // namespace renderer
