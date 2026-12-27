# DayZ: adding attachment slots & overriding vanilla item properties

Lesson note from Zenarchist's video **"How to add attachment slots & override vanilla DayZ item properties"**
(https://www.youtube.com/watch?v=yNrCH2kGIBM, ~11 min, Aug 2025). Study start point t=159s (2:39) is inside the
"always append (`+=`) vs override (`=`)" explanation; the whole video was covered.

## Sources & confidence (read this first)
- The YouTube **player was blocked** on this VM ("Sign in to confirm you're not a bot"), so I could not literally watch frames.
- What I used instead: the video's **full timestamped transcript** (YouTube transcript panel, 0:00–10:56), the **description**,
  the **pinned comment + viewer Q&A**, and the video's official **lesson source code**: https://github.com/ZenarchistCode/ZenTemplate
  (`config.cpp`, `data/gui/imagesets/*`, `scripts/4_World/.../Screwdriver.c`).
- Anything about on-screen visuals (UI, cursor moves) is inferred from narration. Config snippets below are from the ZenTemplate
  repo and match what the transcript describes. Items marked *(transcript only)* were described in speech, not copied from the repo.
- **Proxies / model.cfg / P3D work is NOT covered** in this video (only a stub proxy class in the template; a commenter asked for a follow-up on backpack 3D attachment proxies).

## Tools shown / mentioned
| Tool | Use |
|---|---|
| **Agent Ransack** (any text-search tool) | Search `class Canteen` in all `*.cpp` under the vanilla `DZ` dir (P: drive) to find the vanilla class, its parent, and its `requiredAddons` entry |
| Vanilla files (P:\DZ\... `config.cpp`, `scripts/config.cpp`, `gui/imagesets`) | Copy attachments arrays/slot names (e.g. fireplace, `Slot_MedicalBandage`), look up existing ghost-icon imagesets (`dayz_gui` imageset) |
| Text/code editor (VS / VS Code) | Edit `config.cpp` and Enforce Script overrides |
| **DayZ Workbench** + game | Compile/hot-load and test in-game (offline) |
| Mikero tools (listed resource) | Pack PBO; find `hiddenSelections` names |
| Stringtable Creator tool (listed) | Create `$STR_...` display names |
| Separate video: *How to create imagesets and slot icons* | Custom `ghostIcon` imageset (not covered here) |
| ZenTemplate repo | Ready-made mod skeleton (config.cpp, imageset, scripts, Workbench bat files) |

## Core concepts
1. To change a vanilla class you must **declare its parent chain** in `CfgVehicles` (external-class forward declarations) and list the
   vanilla addon in `CfgPatches.requiredAddons` so your config loads *after* it.
2. **`+=` appends** to an inherited array; **`=` replaces** it. For slots always use `+=` (see pitfalls).
3. A new slot has two halves: the slot **definition** in `CfgSlots`, and the **hookup**: `attachments[] +=` on the *host* item and
   `inventorySlot[] +=` on the *attachable* item.
4. The slot's `name` string is the key used everywhere, including script: `InventorySlots.GetSlotIdFromString("Name")`.

## config.cpp patterns (from ZenTemplate)

### 0. Required addons + forward declarations
```cpp
class CfgPatches
{
    class ZenTemplate
    {
        requiredAddons[] = { "DZ_Data", "DZ_Scripts", "DZ_Gear_Drinks", "DZ_Gear_Medical" };
        // add the addon that defines the item you override (find via Agent Ransack on `class Canteen`)
    };
};

class CfgVehicles
{
    // vanilla parents of what you override, declared EMPTY (no body) and ordered parents-first
    class Inventory_Base;
    class Bottle_Base;     // Canteen : Bottle_Base   (found by searching "class Canteen")
    class Edible_Base;     // PurificationTablets : Edible_Base
    ...
```
Video: "canteen inherits from bottlebase, so I need to copy bottlebase into my config vehicles... then copy this part [`class Canteen: Bottle_Base`]
and now we can override the canteen's attachment slots."

### 1. Host item gets the slot — `attachments[] +=`
```cpp
class Canteen: Bottle_Base
{
    // attachments = which slots (and thus items) can attach ONTO this item
    attachments[] +=
    {
        "ZenExampleSlot"
    };
};
```
Using a **vanilla** slot instead needs no new CfgSlots: search the vanilla item (e.g. `class BandageDressing`), read its
`inventorySlot` (`"MedicalBandage"`), and put that name in `attachments[] += {"MedicalBandage"};` → players can attach bandages to the canteen.

### 2. Attachable item can go in the slot — `inventorySlot[] +=`  *(shown in template; the video's narration focuses on the host)*
```cpp
class PurificationTablets: Edible_Base
{
    // inventorySlot = which slots this item may be attached INTO
    inventorySlot[] +=
    {
        "ZenExampleSlot"
    };
};
```
Both sides must reference the same slot `name`, or the item won't attach.

### 3. Defining a brand-new slot — `CfgSlots`
```cpp
class CfgSlots
{
    // class name MUST be  Slot_<Name>  and  name = "<Name>"  (they must match)
    class Slot_ZenExampleSlot
    {
        name        = "ZenExampleSlot";
        displayName = "$STR_CfgVehicles_PurificationTablets0";   // vanilla stringtable key reused; use your own $STR_ for mods
        ghostIcon   = "set:zen_attachment_icons image:purification_tablets_upsidedown";
    };
};
```
- `ghostIcon`: use **`"missing"`** if you have no image → renders as a plain round circle.
- To reuse a vanilla icon, browse the vanilla `scripts/config.cpp` (imageset list) or open the imageset directly (`gui/imagesets`, `dayz_gui` – long list of image names), then `set:<imagesetName> image:<imageName>`.
- To add your own icon: create an imageset (`.imageset` + `.edds`/`.paa`), register it in `CfgMods > defs > imageSets > files[]` (template does this for `zen_imageset.imageset`). Details are in Zenarchist's separate imageset video.

### 4. Overriding other vanilla properties (inherits from base, just redeclare the value)
*(transcript only – values from the demo)*
```cpp
class Canteen: Bottle_Base
{
    weight       = 500;                 // grams (demo: item then weighs "2 kilos" when 2 L of water is inside)
    itemSize[]   = {1,1};               // 1x1 inventory cell (demo: canteen shrinks to one square)
    varQuantityMax = 2000;              // demo: raised max capacity to 2 L (property copied from vanilla class; quantity shown 50% full)
};
```
Tip from the video: copy the properties you want from the vanilla class into your override, change values, **delete the lines you don't change**
("I'll get rid of all these. They're fine"). Exact vanilla property names (`weight`, `itemSize[]`, `varQuantityMax`, `stackedMax`...) come from the vanilla class you found with Agent Ransack.

### 5. Per-slot stack limit — `stackMax`  *(transcript only)*
Add `stackMax = 1;` to the slot definition so only 1 of a stack can be attached (demo: a 10/10 purification-tablet pack – only 1 unit moves onto the slot, rest stays in hand/stack).
```cpp
class Slot_ZenExampleSlot
{
    name = "ZenExampleSlot";
    displayName = "...";
    ghostIcon = "...";
    stackMax = 1;
};
```
(Don't forget to remove it if you don't want the limit — the author left it in by accident and showed the effect at the end.)

### 6. Attachment categories in the inventory GUI — `GUIInventoryAttachmentsProps`
Needed only if you want the slot grouped under a collapsible category on an item **with cargo**. Without it, attachments appear in a generic category.
```cpp
class Canteen: Bottle_Base
{
    itemsCargoSize[] = {1,1};     // demo added a 1x1 cargo slot (copied from the fireplace) so the category UI shows
    class GUIInventoryAttachmentsProps
    {
        class ZenChlorineTablets            // category class name
        {
            name = "$STR_CfgVehicles_PurificationTablets0";   // category title shown above the group
            description = "";                                  // unused by the game (vanilla leaves it blank)
            attachmentSlots[] = { "ZenExampleSlot" };          // slot NAMES shown inside this category
            icon = "set:zen_attachment_icons image:...";       // category icon (can differ from slot ghostIcon); "missing" = blank circle
        };
        // add more classes for more categories, e.g. one for "MedicalBandage" with icon "missing"
    };
};
```
Pinned comment by author: *"you might not need to add cargo slots to get GUI categories to work so give it a try."* Each category can be minimized in the UI independently.

### 7. Child / retextured items inherit slots
```cpp
class Zen_Canteen_Black : Canteen
{
    scope = 2;
    hiddenSelections[] = { "zbytek" };
    hiddenSelectionsTextures[] = { "ZenTemplate\data\textures\canteen\canteen_black_co.paa" };
};
```
Because it derives from your (already modified) `Canteen`, it inherits the new slots — don't redefine them. (Relevant to commenter question: removing all slots from a child requires an explicit `attachments[] = {};` since `+=` can't subtract.)

## Script side (brief — author defers to a later video)
Slot **name string** is reused in Enforce Script to get the slot id:
```c
int slotId = InventorySlots.GetSlotIdFromString("ZenExampleSlot");
if (slotId == <the slot you got in e.g. EEItemAttached/CanReceiveAttachment>) { ... }
```
Demo placed this on `modded class Screwdriver` purely as an API example ("doesn't make sense on a screwdriver"). Real use: override `CanReceiveAttachment`, `EEItemAttached`, etc.

## Step-by-step procedure
1. **Find the target.** Agent Ransack → search `class <Item>` in `*.cpp` under vanilla `DZ`. Note: file/addon, parent class, existing props, existing `attachments[]`.
2. **Set up your mod `config.cpp`.** Add the vanilla addon to `CfgPatches.requiredAddons`. In `CfgVehicles`, forward-declare parent bases (`class Inventory_Base; class Bottle_Base;`), parents first.
3. **Open the override:** `class Canteen: Bottle_Base { ... };` (same parent as vanilla, no `scope` change unless making a new class).
4. **Pick the slot:**
   - Existing vanilla slot → search the vanilla attachable item for its `inventorySlot`; use that name.
   - New slot → add `class Slot_<Name> { name="<Name>"; displayName=...; ghostIcon=...; };` in `CfgSlots` (class name and `name` must match; `ghostIcon="missing"` if no art).
5. **Append the slot to the host:** `attachments[] += { "<Name>" };`  ← **`+=`, not `=`**.
6. **Allow the item into the slot:** on the attachable item class add `inventorySlot[] += { "<Name>" };` (same name string).
7. *(optional)* Properties: copy `weight`, `itemSize[]`, quantity props etc. from the vanilla class, edit, delete untouched ones.
8. *(optional)* `stackMax = 1;` on the slot for limiting stack attached.
9. *(optional)* GUI categories: add `itemsCargoSize[]` (if needed) and `GUIInventoryAttachmentsProps` with `name/description/attachmentSlots[]/icon`.
10. *(optional)* Custom icon: imageset + register in `CfgMods > defs > imageSets`. Localised names via `stringtable.csv`.
11. **Build/test:** compile with Workbench (file-patching/hotload) or pack PBO, launch, drop/open the item in inventory, drag the attachable on the new slot; verify icon, name, stack limit and that *vanilla slots still work*.
12. **Server caution** before deploying (see pitfalls).

## Pitfalls / gotchas
- **`=` instead of `+=` nukes vanilla slots**: e.g. `attachments[] = {"Book"};` on `FireplaceBase` → fireplace can no longer take any of its normal attachments, only the book.
- **Copying the vanilla array and appending your slot to the end** ("horrible way", common bad habit) also breaks compat: any other mod doing `+=` is overwritten/conflicts. Just `+=` your one slot so many mods can all add slots.
- Edge case: if you must **remove** an existing slot (or replace), you have to override with `=` — then accept the compat risk (fine for a private server modpack; avoid for Workshop mods).
- **Slot class name must be `Slot_<Name>` and `name="<Name>"` must match**; the host's `attachments[]`, the item's `inventorySlot[]`, GUI `attachmentSlots[]` and script strings all use `<Name>`, not the `Slot_` class name.
- No `ghostIcon` art → set `"missing"` (round blank circle), don't leave empty/invalid.
- Missing `requiredAddons` / forward declarations → "undefined base class" or your override loads before vanilla and gets overwritten.
- `description` in GUI categories is unused in-game (vanilla leaves blank).
- Without `GUIInventoryAttachmentsProps`, attachments appear in the generic category; categories can be tested without cargo — try first.
- **Live-server danger (pinned comment):** removing/changing an attachment slot on an existing item can make **already-persisted items delete their attachments** (players will complain). Adding slots is safe; removal is not. Test on a copy.
- Leaving test values (`stackMax = 1`, silly weights, screwdriver demo script) in release builds.
- Viewer-reported issues (not solved in video):
  - Added slot to a weapon family works only if the exact class (e.g. `M4`) is overridden, not a base class (inheritance order/`scope`/forward declaration must match the actual vanilla parent).
  - Slot showing on grill/pot but cooking logic doesn't treat the new attachment as a cooking container (needs script, not config).
  - Slot on a ghillie doesn't show on the player character: that needs a **proxy** + model/clothing work (not covered).
  - Weapon recoil/handguard behaviour is Enforce/CfgWeapons work, not slot work.

## Proxies / model work
Not shown. The template only contains a stub:
```cpp
class CfgNonAIVehicles
{
    class ProxyAttachment;
    class ProxyExampleItemProxy : ProxyAttachment
    {
        scope = 1;
        inventorySlot = "ExampleSlot";          // single string here, matches slot name
        model = "\ZenTemplate\data\models\yourmodel\proxy\yourproxyfile.p3d";
    };
};
```
Showing an attached item on the host's 3D model needs: a proxy in the host P3D (Proxy LOD / memory points), a `CfgNonAIVehicles` `Proxy*` class pointing at the proxy model with `inventorySlot`, and a `model.cfg` entry/selection. The author has been asked to cover this in a future video.

## Applying to this project (Kiwiana clothing)
Clothing mods inherit `Clothing_Base`/`Top_Base`-style classes; if you retexture or re-class vanilla clothing and want extra attachment slots (e.g. patch/badge slot), use the same pattern: `attachments[] +=` on the vanilla parent (forward-declared in `CfgVehicles`), a `CfgSlots` entry, and `inventorySlot[] +=` on the attachable item. Keep slot additions as `+=` so they don't conflict with other mods.

## Video outline (transcript timestamps)
- 0:00 Chapter 1: preparing to override — find class with Agent Ransack, copy parent base + class into `CfgVehicles`
- 1:05 Add attachments array; **append (`+=`) vs override (`=`)** explanation (fireplace/book example) ← requested start ≈2:39 (when `=` is justified)
- 3:12 Using an existing vanilla slot (MedicalBandage on canteen)
- 3:50 Creating a new slot in `CfgSlots` (Slot_ naming, displayName, ghostIcon, `missing`, vanilla imagesets)
- 5:37 Slot name used in scripts (`GetSlotIdFromString`)
- 6:28 In-game test (Chlorine Tabs slot, purify canteen from slot)
- 6:51 Override vanilla properties (weight 500, itemSize 1x1, quantity 2 L)
- 7:35 `stackMax` for slot
- 8:06 GUI attachment categories + cargo (`GUIInventoryAttachmentsProps`)
- 10:42 stack-max demo; wrap-up
