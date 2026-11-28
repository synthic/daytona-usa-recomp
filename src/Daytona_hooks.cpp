// Daytona - ReXGlue Recompiled Project

#include <rex/ui/ui_system.h>

#include "generated/default/Daytona_funcs.h"

constexpr uint64_t kD3DLockNoOverwrite = 0x1000;

constexpr uintptr_t kProjectionStack = 0x825582A8;
constexpr uintptr_t kProjectionDirty = 0x825582B8;

constexpr int kClipX[] = {0, 16, 32, 48};

// Expand clip space for ultrawide aspect ratios

bool final_blit = false;
float horizontal_scale = 1.0f;

REX_HOOK_RAW(sub_8212EC98) {
  auto* ui = REX_INTERFACE(rex::ui::IUISystem);
  std::string aspect_ratio = ui->GetSettings().aspect_ratio.Get();

  // Set horizontal scale factor based on aspect ratio setting
  if (aspect_ratio == "21:9") {
    horizontal_scale = 16.0f / 21.0f;
  } else if (aspect_ratio == "32:9") {
    horizontal_scale = 16.0f / 32.0f;
  } else {
    __imp__sub_8212EC98(ctx, base);
    return;
  }

  // Bypass hook if final blit has started
  if (final_blit) {
    __imp__sub_8212EC98(ctx, base);
    return;
  }

  uint32_t top = REX_LOAD_U32(kProjectionStack);
  uint32_t saved[4];

  // Scale projection matrix by the horizontal scale factor
  for (int i = 0; i < 4; ++i) {
    saved[i] = REX_LOAD_U32(top + kClipX[i]);
    float scaled = std::bit_cast<float>(saved[i]) * horizontal_scale;
    REX_STORE_U32(top + kClipX[i], std::bit_cast<uint32_t>(scaled));
  }

  // Flush modified projection matrix
  __imp__sub_8212EC98(ctx, base);

  // Write back original values
  for (int i = 0; i < 4; ++i) {
    REX_STORE_U32(top + kClipX[i], saved[i]);
  }
}

REX_HOOK_RAW(sub_821B7748) {
  final_blit = true;

  // Blit final composite texture to the backbuffer
  __imp__sub_821B7748(ctx, base);

  final_blit = false;

  // Mark projection stack dirty to force a rebuild on next frame
  REX_STORE_U8(kProjectionDirty, 1);
}

// Unset D3DLOCK_NOOVERWRITE flag when updating graphics buffers to prevent texture corruption

// IDirect3DVertexBuffer9::Lock
REX_HOOK_RAW(sub_82221780) {
  ctx.r6.u64 &= ~kD3DLockNoOverwrite;
  __imp__sub_82221780(ctx, base);
}

// IDirect3DIndexBuffer9::Lock
REX_HOOK_RAW(sub_822217D0) {
  ctx.r6.u64 &= ~kD3DLockNoOverwrite;
  __imp__sub_822217D0(ctx, base);
}

// Replace native achievements UI

REX_HOOK_RAW(sub_821F2AD0) {
  auto* ui = REX_INTERFACE(rex::ui::IUISystem);
  ui->ShowOverlay("achievements", true);
}
