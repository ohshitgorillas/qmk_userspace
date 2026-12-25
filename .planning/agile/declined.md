# Declined: findings this repository said no to

Written by `issue-filing.mjs file` when a gate's finding is DECLINED, read by
`issue-filing.mjs unfixed` as the set it must never ask about again. Same row
grammar as filed.md: the date, the provider, the repository slug, the finding's
(file, claim) fingerprint and its title.

NOT part of the recall corpus and not a queue. `planning.mjs recall` reads
the task records and filed.md by explicit path, and
this file is deliberately absent from that list - a decline is a closed
question, and putting closed questions in front of a planner is the
accumulation the corpus rules exist to prevent. Query it, do not load it.

A line that is not a row is skipped, so a human note added here changes nothing
the seam reads.

- 2026-12-22 github ohshitgorillas/qmk_userspace 5b040b6f31d07e0a: [cadence 5b040b6f31d07e0a] No key combination can send a literal Shift+Backspace any more. The user's relayed request says they are annoyed at losing Shift+Backspace on Win/Linux and suggests Extend+S
- 2026-12-23 github ohshitgorillas/qmk_userspace 661821fa6372529b: [cadence 661821fa6372529b] process_next_tab leaves Cmd+Shift set as weak mods for as long as J is held on macOS, and the other keys handled in process_record_keymap never clear weak mods, so a key rol
