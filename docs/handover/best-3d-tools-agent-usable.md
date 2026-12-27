# Best agent-usable 3D tools (DayZ clothing / items)

Short market + practicality check for Cursor Project / cloud workers driving Harri’s DayZ pipeline (Object Builder → `.p3d`, ImageToPAA → `.paa`). Dated Dec 2026.

---

## Verdict

**Pick Meshy as the agent-driven generator.** It is the only major AI 3D suite with an official remote MCP (`https://mcp.meshy.ai/mcp`, name `meshy`) that cloud agents can call once OAuth or an API key is connected: text/image/multi-image → 3D, remesh, retexture, download as **OBJ / FBX / GLB** (also USDZ, STL, 3MF, `.blend`). That matches the agent stack better than Tripo or Rodin today.

**Nothing AI generates is DayZ-ready clothing.** Wearables still need DayZ character skeleton weights, named selections, Geometry/Fire/Memory LODs, and Object Builder (or Blender + FBX→p3d). For the Jesus outfit and similar packs, prefer **vanilla MLOD reskins + photoreal `_co` layers** first; use Meshy for **props, accessories, hard-surface add-ons, and blockout silhouettes**, then hand-fit in Object Builder.

---

## 1. Market snapshot (late 2026)

| Tool | Quality for game assets | Exports | Pricing / API (ballpark) | DayZ / OB friendliness | Agent drive? |
|------|-------------------------|---------|---------------------------|------------------------|--------------|
| **Meshy** (5→7.x) | Best all-rounder; strong PBR textures; remesh/low-poly options; usable props & stylized chars | GLB, FBX, OBJ, USDZ, STL, BLEND, 3MF | Free (limited / CC BY); Pro ~€19–$20/mo + credits; **API needs Pro+**; remote MCP on any plan (credits from account) | FBX/OBJ → Blender cleanup → Object Builder import (scale often 0.01). No native `.p3d` | **Yes — official remote MCP** |
| **Tripo** | Fast; strong stylized; solid humanoid rigs; weaker hard-surface vs Rodin | GLB default; convert to FBX/OBJ/etc. | Pro ~$20/mo; **pay-as-you-go API** (~$0.20–$0.40 textured) | Same FBX→OB path | API only (no first-party MCP as strong as Meshy’s) |
| **Rodin / Hyper3D** | Highest geometric fidelity; best hero hard-surface; dense meshes → retopo | GLB, FBX, OBJ, USDZ, STL | Creator ~$30/mo; **full API on Business ~$120/mo** | Same path; more retopo work | API (Business); third-party fal.ai MCP wrappers exist |
| **Luma Genie** | — | — | **Sunset 1 Jan 2026** | — | Dead |
| **CSM** | Was strong on topology | — | **Acquired; csm.ai offline ~2026** | — | Dead |
| **InstantMesh** | Quick image→mesh prototypes; weaker textures/topo vs commercial suites | Mesh (OBJ/GLB via hosts) | OSS (Apache); needs local GPU; unmaintained since ~2025 | Prototype only | Local GPU or fal.ai / HF Space wrappers — **not ideal on cloud VMs** |

Sources: Meshy remote MCP docs; Meshy/Tripo/Hyper3D pricing pages; independent 2026 comparisons (Oryn, StraySpark, AI Unpacker).

### Clothing vs props (honest)

- **Props / small gear** (sporran pouch as attachment, belt buckle, glasses frames, static decor): AI mesh → remesh → FBX → OB is viable.
- **Worn clothing** (tunic, robe, kilt, hat): AI output is usually one fused “statue” mesh, wrong topology for DayZ slots, no correct survivor bone weights. Meshy/Tripo auto-rig targets generic bipeds, **not** DayZ’s clothing `model.cfg` / character skeleton.
- **Photoreal fabric look**: still better as **texture work on vanilla UVs** (current Jesus-outfit path) than as AI geo.

---

## 2. What *this* agent stack can actually use

### Agents can drive (with setup)

| Path | Status | Notes |
|------|--------|--------|
| **Meshy remote MCP** | Installed globally as `meshy` → `https://mcp.meshy.ai/mcp` | Tools include `get_balance`, `get_account`, `text_to_3d_preview` / `refine`, `image_to_3d`, `multi_image_to_3d`, `texture_model`, `remesh_model`, `rig_model` / animate, `create_upload`, `download_model` (returns link; agent must curl/save). OAuth or `Authorization: Bearer msy_…`. Local `@meshy-ai/meshy-mcp-server` sunsets **15 Mar 2027** — stay on remote. |
| **REST APIs** (Meshy Pro+, Tripo, Rodin Business, fal.ai) | Usable if secrets / keys are in the environment | Agent can script generate → download → store under `media/`. |
| **Browser / desktop automation** | Limited | Can open Meshy web UI in a pinch; poor for Object Builder / DayZ Tools. |
| **Download + file handoff** | Yes | Save OBJ/FBX/GLB + PNG maps into Project `media/`; Harri imports locally. |

### Agents cannot replace (Harri / Windows DayZ machine)

| Tool | Why local |
|------|-----------|
| **DayZ Object Builder** | Only reliable `.p3d` authoring; LODs, selections, convex geo |
| **Blender** (+ optional DZOB / Arma-style toolboxes) | Retopo, UV, weight to DayZ skeleton, FBX prep |
| **Substance / GIMP / TexView2 / ImageToPAA** | Fabric paint + `_co` / `_nohq` / `_smdi` → `.paa` |
| **InstantMeshes / manual remeshers** | Topology cleanup Harri controls |
| **AddonBuilder / Diag playtest** | Pack and in-game validation |

Cloud Linux VMs do **not** ship DayZ Tools or a `P:` drive. Treat AI 3D as **upstream mesh/texture generators**, not as a p3d factory.

---

## 3. Recommendation for Harri’s workflow

### Ranked picks

1. **Meshy (primary) — agent-driven**  
   Use MCP: image-to-3D / multi-image from clothing refs → remesh for lower poly → download **FBX or OBJ** + textures → Harri (or Blender) → Object Builder. Best for **props, hats as blockouts, attachments, environment bits**, and quick silhouette tests. Keep Pro (or higher) if you want commercial ownership + API-grade volume; Free MCP works but downloads/credits/licensing are tighter.

2. **Tripo (runner-up) — API when Meshy is wrong fit**  
   Cheaper per textured model; good for **fast stylized props** and iteration volume. Use when Meshy textures feel off or credit cost bites. Wire via API key, not as the default agent path.

3. **Rodin / Hyper3D (specialist) — hero hard-surface only**  
   When a single prop needs max geo fidelity (metal buckle, ornate cross, sculpted detail). Expect denser meshes and more Blender retopo. Prefer Business plan only if agents must call the API; otherwise Harri runs Creator in the browser.

4. **Skip / archive**  
   Luma Genie, CSM — gone. InstantMesh — local/hobby only; don’t build the DayZ pipeline on it.

### Suggested agent pipeline (custom piece)

```
Ref PNGs (Jesus layers / photos)
  → Meshy MCP: image_to_3d or multi_image_to_3d
  → remesh_model (game poly budget)
  → download_model as FBX (+ texture maps)
  → store under media/…/ai-meshes/
  → [Harri] Blender: retopo / UV / fit to survivor / weights
  → Object Builder: import FBX → LODs / selections → .p3d
  → ImageToPAA → config.cpp
```

### When *not* to generate geo

If a vanilla class already matches the silhouette (tee ≈ tunic, pants ≈ kilt volume, cowboy hat ≈ sombrero start), **reskin only** — see `docs/jesus-outfit-p3d-rundown.md`. AI 3D adds cost and still dumps you into Object Builder for clothing.

---

## Gaps to remember

- **No agent → `.p3d`.** Conversion is always Object Builder (or Blender DZOB export) on a DayZ Tools machine.
- **Clothing topology / DayZ rigging** is the hard gap; generators optimize for game engines with different skeletons.
- **PBR from Meshy ≠ DayZ maps.** Remap albedo → `_co`, normals → `_nohq`, pack spec/gloss into `_smdi`; don’t rename GLB materials and hope.
- **MCP must be authenticated** on the cloud agent (OAuth or API key without IP allowlist). If tools don’t appear, finish `/mcp` auth and start a new chat.
- **Credits burn on retries.** Prefer image/multi-view from locked photoreal layers over vague text prompts for clothing-shaped assets.

---

## Practical next steps for Harri

1. Confirm Meshy MCP auth on the cloud agent VM (`get_balance` smoke test).
2. Keep Meshy Pro (or Studio) if shipping commercial Workshop content.
3. Pilot one **prop** (sporran / buckle) end-to-end: Meshy → FBX → OB → p3d — before attempting a full robe mesh.
4. Keep Jesus tunic/kilt on the **vanilla-reskin** path unless silhouette truly needs new geo.
