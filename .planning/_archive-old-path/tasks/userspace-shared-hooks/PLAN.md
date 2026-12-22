# Task: shared Leader sequences and OS detection in the userspace

`users/ohshitgorillas/` becomes the one home of `leader_end_user` and
`process_detected_host_os_user`. The owner's decision: FrogEC's Leader set is
what every board gets, so the go-to app sequences go. Keymaps not named
`ohshitgorillas` join with `USER_NAME := ohshitgorillas` in `rules.mk`; no
keymap is renamed, because `geonworks/frogmini/fmh`, `4pplet/waffling60` and
`hineybush/h60` declare both `60_hhkb` and `60_ansi_tsangan_split_bs_rshift`,
and two `ohshitgorillas` keymaps would collide there.

Baseline before any edit (single-job `qmk compile` from `~/qmk`): images of
`cipulot/ec_60x:frogec`, `luminkey/lx60`, `mechlovin/zed60`, `neo/neo60` and
`planck/rev7` at `ohshitgorillas`, `hineybush/h60:osg_h60` and
`keebsforall/freebirdtkl:tradansi`, pass or fail recorded.

## 1. Userspace owns both hooks

**Files:** `users/ohshitgorillas/ohshitgorillas.c`, `ohshitgorillas.h`, `README.md`, `osg60.c` (deleted), `secrets.h` (ignored, local only)
**Action:** Replace `leader_end_user` with FrogEC's function verbatim: no go-to block, no `o s g`. Wrap it in `LEADER_ENABLE` and its autocorrect toggle in `AUTOCORRECT_ENABLE`. `process_detected_host_os_user` keeps the default-layer behavior (macOS/iOS layer 0, others layer 1) and gains the Alt/GUI swap FrogEC and `tradansi` use, chosen per keymap by `#define OSG_OS_SWAP_ALT_GUI` in its `config.h`; wrap it in `OS_DETECTION_ENABLE`. Delete the unreferenced `osg60.c` and the two redundant prototypes in the header. FrogEC's `secrets.h` moves to `users/ohshitgorillas/secrets.h`; the old one stays beside it as an ignored `secrets.h.bak`.
**Verify:** Every `ohshitgorillas` target that built at baseline still builds. `grep -c F23 users/ohshitgorillas/ohshitgorillas.c` prints 0. Testing stops at the compile: the function body is FrogEC's, moved, and there is no host-side harness.

## 2. FrogEC uses the userspace

**Files:** `layouts/60_hhkb/frogec/{keymap.c,config.h,rules.mk}` plus the rest of the so far untracked keymap directory
**Action:** Remove the local `process_detected_host_os_user`, `leader_end_user` and their includes. Add `USER_NAME := ohshitgorillas` and `#define OSG_OS_SWAP_ALT_GUI`.
**Verify:** `qmk compile -kb cipulot/ec_60x -km frogec` exits 0, the build log shows `users/ohshitgorillas/ohshitgorillas.c` compiling, and the `keymaps` table in the ELF is byte-identical to the baseline's. Image size within a few bytes of the baseline (the code moved, nothing was added). This is a strong area (a keymap), and the table comparison is the check that no key moved.

## 3. The other boards with a Leader key

**Files:** `layouts/60_ansi_tsangan_split_bs_rshift/osg_h60/rules.mk` (plus the untracked directory), `keyboards/keebsforall/freebirdtkl/keymaps/tradansi/{keymap.c,config.h,rules.mk,keymap.json}`
**Action:** Both have `QK_LEAD` and no sequences today. `osg_h60`: `USER_NAME := ohshitgorillas`. `tradansi`: the same, `#define OSG_OS_SWAP_ALT_GUI`, drop its local OS function, add a `keymap.json` with the `xcase` and `spongemock` modules the sequences call.
**Verify:** Both compile, each log shows the userspace file compiling, and each `keymaps` table is byte-identical to its baseline.

## Outcome

Shipped in `ba3e9f7` (userspace), `be6cc49` (FrogEC), `efa679a` (`osg_h60`, `tradansi`).
`frogec`, `osg_h60` and `tradansi` build, link `users/ohshitgorillas/ohshitgorillas.c`, and their `keymaps` tables are byte-identical to the baselines; the FrogEC image is the same size (65172 bytes). `osg_h60` grew 840 bytes and `tradansi` 2812, the sequences they did not have before.
`luminkey/lx60` and `mechlovin/zed60` at `ohshitgorillas` failed at baseline on `IP_SUBNET` and `PERSONAL_DOMAIN` and build now.
Not fixed, both failing before this task for unrelated reasons: `planck/rev7:ohshitgorillas` (`rules.mk` names a missing `osgplanck.c`; the userspace file itself compiles there) and `neo/neo60:ohshitgorillas` (the board definition under `keyboards/neo/neo60` has no layouts).
Deviation: my edit script emptied the three `rules.mk` files once; they were restored from the content read earlier (`tradansi` from git) and the builds above are from after the restore.
