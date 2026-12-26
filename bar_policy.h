#pragma once
#include "volume.h"

/* Only the combination observed with an unavailable Bluetooth volume control. */
static inline int bar_allowed(int is_shell,int streaming,int mode,int flags) {
    return is_shell && streaming && mode==4 && flags>=0 && (flags & 0x10);
}
static inline unsigned bar_step(unsigned v) {
    /* Native zero means silent. Reserve step 1 for both quietest nonzero levels. */
    return (v&MUTE) ? 0 : (v ? v : 1);
}
