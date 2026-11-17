#pragma once

// leader: waits for the first key, no sequences defined yet
#define LEADER_NO_TIMEOUT
#define LEADER_TIMEOUT 400

// two layers
#define LAYER_STATE_8BIT

// no locking Caps Lock switch
#undef LOCKING_SUPPORT_ENABLE
#undef LOCKING_RESYNC_ENABLE
