# Task: clangd-every-keymap

## What shipped

- clangd showed false errors (an undeclared LAYOUT macro) in every keymap.c but the last one built: qmk compile --compiledb indexes one build, and its clean deletes the other builds' generated headers.
- bin/compiledb builds the seven targets serially under nice, keeps each target's generated src/ under .cache/compiledb, adds an entry per keymap.c cloned from keymap_introspection.c, and merges one database there; .clangd reads it through CompilationDatabase, so qmk compile --compiledb no longer clobbers it.
- The 60% keymap is indexed as the Bastion60. bin/compiledb --check runs clangd on every keymap: all seven clean.
- The risk review's one low finding (generated sources' file field and an unanchored path rewrite) was fixed in 3125262.

## Commits

| Task | Commit | Description |
| --- | --- | --- |
| 1 | d2509d4facbd58d2bb3b9ee2a19c457f82f83dc4 | fix(clangd): every keymap resolves at once, from one merged database |
| 1 | 312526287f3b9ee39c031efb83b9616aab44607a | fix(clangd): generated sources point at their kept copies too |

## Files

### Task 1: clangd-every-keymap

- **Files:** .clangd, bin/compiledb
