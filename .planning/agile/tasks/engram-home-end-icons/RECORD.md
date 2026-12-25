# Task: engram-home-end-icons

## What shipped

- Engram's Home and End keycap icons (the U and O positions, Engram L and W) are now the plain arrow with a 2-unit bar 16 units tall, in the Aubergine, Aubergine Simple, Pine and Pine JBM designs for Yuzu.
- They were Material's keyboard_tab glyph, whose arrowhead is 12 units across, next to plain arrows and Page Up/Down icons with a 16-unit head, so they looked smaller and flatter than their neighbors.
- Slate and Soil are unchanged: their icon set draws Home and End on the same arrow as its plain arrows.
- Checked by parsing each file before and after (two vectDef values changed per file, nothing else) and by rendering the eight arrow icons side by side. Not imported in Yuzu's editor.
- Engram 2.40 Aubergine.png is the owner's render from Yuzu and still shows the old Home and End icons.

## Commits

| Task | Commit | Description |
| --- | --- | --- |
| 1 | 53a4175c48e046fbd55bdeb7c618e10016f91eaf | fix(planck): Engram's Home and End keycap icons use the same arrow as the other arrow icons |

## Files

### Task 1: engram-home-end-icons

- **Files:** layouts/ortho_4x12_2u_right/engram/Engram 2.40 Aubergine Simple.json, layouts/ortho_4x12_2u_right/engram/Engram 2.40 Aubergine.json, layouts/ortho_4x12_2u_right/engram/Engram 2.40 Pine JBM.json, layouts/ortho_4x12_2u_right/engram/Engram 2.40 Pine.json
