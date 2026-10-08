#include <cstdint>

#include <rex/hook.h>

#include "generated/default/Daytona_init.h"

constexpr uint64_t kD3DLockNoOverwrite = 0x1000;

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
