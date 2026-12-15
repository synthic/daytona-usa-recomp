// Daytona - ReXGlue Recompiled Project

#include <rex/app/title_app.h>
#include <rex/kernel/kernel_settings.h>
#include <rex/kernel/title_paths.h>
#include <rex/platform/file.h>
#include <rex/ui/ui_system.h>

#include "generated/default/Daytona_init.h"

class DaytonaApp : public rex::app::TitleApp {
 public:
  DaytonaApp() : TitleApp("Daytona", kPPCImageConfig) {}

  rex::Result<void> OnConfigure(rex::SettingsRegistry& settings) {
    auto& kernel = GetTitleRuntime().GetKernelSettings();
    auto& title = GetTitleRuntime().GetTitlePaths();
    auto& ui = GetUI().GetSettings();

    const std::filesystem::path stfs_path =
        "58410B1D/000D0000/80B8DCD51DE8B34C1513FFB1C66F3BE73B74823958";

    if (std::filesystem::exists(rex::platform::GetExecutableFolder() / stfs_path)) {
      REX_TRY_VOID(title.game_root.Set("{app.root}" / stfs_path));
    } else if (std::filesystem::exists(rex::platform::GetExecutableFolder() / "assets")) {
      REX_TRY_VOID(title.game_root.Set("{app.root}/assets"));
    }

    REX_TRY_VOID(kernel.license_mask.Set(1));
    REX_TRY_VOID(ui.resolution.Set("1080p"));
    REX_TRY_VOID(ui.title.Set("Daytona USA"));

    return rex::Ok();
  }

  void OnTitleExit(rex::kernel::TitleExitReason reason) { rex::app::RequestShutdown(0); }
};

REX_TITLE_APP(DaytonaApp)
