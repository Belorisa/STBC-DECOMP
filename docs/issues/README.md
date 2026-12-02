# Playtest issues

Behaviour problems seen in the source-linked game (`tools/sourcelink.py`) that the byte gate can't see. Each entry
gives what was seen, how to reproduce it, the logs, and what is known about the cause. An entry is removed once its
fix is merged and a playtest confirms it.

## Black 3D view and UI text after a fullscreen screen loss ("Texture Upload Failed")

**Status:** parked (user's decision, 2026-11-29). Seen once and not reproduced, and it may be a rare retail behaviour
too: the message is retail's own. It is worked on again only if it happens again; add each new sighting's log here.
Players' guides for the retail game (TrekCore's among them) list black screens, flickering and Direct3D/DirectDraw
conflicts on modern display setups as common problems of retail itself. A sighting therefore counts as ours only
when retail, run the same way on the same machine, doesn't show it.

**Seen:** 2026-11-29, in the source build of main `d459a23b1`, fullscreen 1024x768, Direct3D T&L HAL (NVIDIA GeForce
RTX 5060 Ti). The save C-E1M3-Gaunt.BCS was loaded through `crashprobe.py --load`. The user opened the pause menu and
alt-tabbed while playing. After closing the menu, everything rendered in 3D was black. The UI still drew, but the text
inside it was black too.

**Log:** `2026-11-29-texture-upload-failed.log` (crashprobe's capture of the game's OutputDebugString lines):

- `NI D3D Renderer: (Runtime): Recovered from Alt-Tab or minimization of application` appears 4 times (lines 598,
  2732, 3081 and 3669).
- The first recovery, during the load, is followed by no failure. Every recovery after it is followed by runs of
  `Texture Upload Failed`, 140 in all, from line 2733 on.
- `NI D3D Renderer WARNING: (Shutdown): Vertex buffer has extra reference` appears 2,945 times.

```
ods: NI D3D Renderer: (Runtime): Recovered from Alt-Tab or minimization of application
ods: Texture Upload Failed
ods: Texture Upload Failed
...
ods: NI D3D Renderer WARNING: (Shutdown): Vertex buffer has extra reference
ods: NI D3D Renderer: (Runtime): Recovered from Alt-Tab or minimization of application
ods: Texture Upload Failed
```

**Retail, for comparison:** `2026-11-29-retail-recoveries.log`. In a retail run the same day, the screen was lost and
recovered 3 times, giving 0 `Texture Upload Failed` and 2 `Vertex buffer has extra reference`. Both messages are the
original engine's own: the strings are in retail's stbc.exe.

**Not reproduced:**

- The user tried the pause menu and alt-tab many times by hand and couldn't trigger it again.
- No automatic run logged a recovery or an upload failure: about 14 fullscreen runs of retail and ours, plus windowed
  runs.
- Some fullscreen runs saved black screenshots after the pause menu, but the user, watching, saw the game render
  normally. Those screenshots are an artefact of capturing a fullscreen DirectDraw surface; don't measure this bug with
  screenshots.

**Leads:** the device-restore path that re-uploads textures after a screen loss. That is NiDirect3D's Alt-Tab
recovery (formerly NiD3DRender), D3DTextureManager / D3DLRUTextureManager, NiDDImage and NiRawImageData. Several of
these changed on 2026-11-29:

- D3DLRUTextureManager::Create was rewritten as its debug copy;
- `currentTable` was renamed `currentStage`;
- NiRawImageData's parameters became const;
- NiDDImage::CopyExtRawDataToDDSurface's helper now takes a `const NiDDPixelDesc *`.

A non-matching function on that path can behave differently from retail without the gate noticing. Count
`Texture Upload Failed` in the log.

**The restore path, read 2026-11-29:**

- **What runs:** NiD3DRender::BeginPaint and ClearBuffer ask DDFramebuffer::IsLost, then run
  NiD3DRender::LostSurfaceRestore (0x7C45B0). That calls DDFramebuffer::Restore (back, front and z surfaces, then
  `RestoreAllSurfaces`), then SetRenderTarget, then D3DLRUTextureManager::LostSurfaceRestore, which marks every texture
  for upload.
- **Where the message comes from:** `Texture Upload Failed` is printed by D3DLRUTextureManager::UploadTexture (0x7D5310)
  when the texture's Blt fails with anything but DDERR_WASSTILLDRAWING. There is no retry. Its caller UpdateTexture
  (0x7D6800) then marks the entry as up to date anyway, so the texture stays unfilled (black) until something marks it
  again. A second loss during the re-upload would give exactly the logged pattern.
- **All of this is matched code,** so retail behaves the same.
- **The non-matching functions near the path:**
  - NiD3DRender::SetCurrentFramebuffer 0x7C3290 (DIFF 90.3): the third caller of IsLost and LostSurfaceRestore, and
    the first function to check (behave/replay) if the bug returns;
  - CreateDeviceAndBuffers 0x7C3480;
  - GetCompatibleDeviceDesc 0x7C0160;
  - D3DLRUTextureManager::FindTextureToEvict 0x7D57F0 (LRU eviction, if video memory is short after a restore).
- **A forced restore:** `crashprobe --lose T ...` makes the renderer take the restore path on demand, retail's image
  included. Windowed, `--lose 55 65`: ours and retail both logged 2 recoveries and 0 upload failures, so the re-upload
  itself behaves alike. A real loss (a fullscreen mode switch, or a second loss during the re-upload) wasn't tried.

**The user's theory: the display-mode switch.** In fullscreen the game takes the display exclusively and switches the
whole PC to 1024x768. Alt-tab switches back to the desktop mode (the black flash and lag the user notices), which
loses every video-memory surface. On return the game restores them and re-uploads its textures: that is the
"Recovered" message. Several switches close together, a second loss arriving while the re-upload runs, would make the
uploads fail. This fits all three facts: the first recovery in the log was clean and the later ones failed; nothing
was seen windowed, where no mode switch happens; and retail recovered 3 times without failing (luckier timing, or our
build handling a repeated loss differently). A reproduction therefore needs fullscreen and repeated focus losses close
together, for example a quick alt-tab, return, alt-tab; a windowed minimize and restore doesn't switch the mode.
