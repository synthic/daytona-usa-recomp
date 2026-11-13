// Daytona - ReXGlue Recompiled Project

#include <rex/app/title_app.h>
#include <rex/kernel/kernel_settings.h>
#include <rex/kernel/title_paths.h>
#include <rex/ui/ui_system.h>

#include "generated/default/Daytona_init.h"

class DaytonaApp : public rex::app::TitleApp {
 public:
  DaytonaApp() : TitleApp("Daytona", kPPCImageConfig) {}

  rex::Result<void> OnConfigure(rex::SettingsRegistry& settings) {
    auto& kernel = GetTitleRuntime().GetKernelSettings();
    auto& title = GetTitleRuntime().GetTitlePaths();
    auto& ui = GetUI().GetSettings();

    (void)kernel.license_mask.Set(1);
    (void)title.game_root.Set("{app.root}/assets");
    (void)ui.resolution.Set("1080p");
    (void)ui.title.Set("Daytona USA");

    return rex::Ok();
  }

  void OnTitleExit(rex::kernel::TitleExitReason reason) { rex::app::RequestShutdown(0); }
};

REX_TITLE_APP(DaytonaApp)
