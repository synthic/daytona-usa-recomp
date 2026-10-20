#include <bit>
#include <cstdint>

#include <rex/hook.h>

#include "generated/default/Daytona_init.h"

constexpr uint64_t kD3DLockNoOverwrite = 0x1000;

constexpr uintptr_t kProjectionStack = 0x825582A8;
constexpr uintptr_t kProjectionDirty = 0x825582B8;

constexpr int kClipX[] = {0, 16, 32, 48};
constexpr float kHorizontalScale = 16.0f / 21.0f;

// Change aspect ratio to 21:9 if ultrawide mode is enabled

bool final_blit = false;

REXCVAR_DECLARE(bool, ultrawide);

REX_HOOK_RAW(sub_8212EC98) {
  // Bypass hook if final blit has started or ultrawide mode is disabled
  if (final_blit || !REXCVAR_GET(ultrawide)) {
    __imp__sub_8212EC98(ctx, base);
    return;
  }

  uint32_t top = REX_LOAD_U32(kProjectionStack);
  uint32_t saved[4];

  // Scale projection matrix by the horizontal scale factor
  for (int i = 0; i < 4; ++i) {
    saved[i] = REX_LOAD_U32(top + kClipX[i]);
    float scaled = std::bit_cast<float>(saved[i]) * kHorizontalScale;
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

// Disable native achievements UI

REX_STUB(sub_821F2AD0)
