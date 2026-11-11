# Kid Pix Deluxe 3X

This port is of Kid Pix Deluxe 3X 1.2.4 (`1.2.4f1`, `com.mackiev.kidpix`), the `KPD3X.zip` on the MacKiev mirror. It is a separate
version, with its own build, bundle and data. The Kid Pix 3D ports (English `KidPix3D-Universal2`, Spanish Edition, UK Edition) are
separate too. The code comes from the UK Edition port. Kid Pix Deluxe 3X is Kid Pix 3D's predecessor: the same engine and the same
tool data, without the 3D toons, costume frames, movies and anaglyph that Kid Pix 3D added.

| | Kid Pix 3D (English) | Kid Pix Deluxe 3X |
|---|---|---|
| Version | 2.2.4 (build 1137) | 1.2.4 (`1.2.4f1`) |
| Bundle id | `com.mackiev.kidpix3d` | `com.mackiev.kidpix` |
| Executable | `Kid Pix 3D` (i386 + ppc) | `Kid Pix Deluxe 3X` (i386 + ppc) |
| Strings | `en.lproj` | `English.lproj` |
| Toons | 2D (Flash) and 3D (`Toons/3D*.klb`) | 2D only |
| Movies, costume frames | `Libraries/Movies`, `Frames.klb` | none |
| Start-up movie | 13 scripts over the stars | the title picture, patched by two scripts |

## Getting the original

The zip is the installed app, with its Libraries already in `Contents/Resources`; it needs no installer.

    mkdir -p dl orig && curl -o dl/KPD3X.zip "https://repo.mariocube.com/Software%20MacKiev/Kid%20Pix%20Deluxe%203X/Kid%20Pix%20Deluxe%203X.zip"
    ditto -x -k dl/KPD3X.zip orig

`tools/mkbundle.sh` and `tools/test_all.sh` expect it at `kidpix3d-work/deluxe3x/orig` beside the repository (`ORIG`, `KP3D_ORIG`).

## Layout

- `Resources/KPD3.cfg` and `Resources/Data/*.MHK`, shared and localized archives together, as in the UK Edition.
- `Resources/Libraries/<Backgrounds, Sounds, Stamps, Stickers, Toons>`: no `Movies` or `Frames`.
- `Resources/Idea Machine`.
- `Resources/English.lproj` for the strings, plists, the user guide and `Localized.rsrc`, whose `MENU` resources are the menu bar.

`KPPaths` already takes `English.lproj` as the localized folder.

## The data against 2.2.4

`tools/variant/mhkdir.c` compared each archive, resource by resource. The tool data is 2.2.4's: `Anims`, `Brushes`, `CutRgns`,
`Cyclic`, `FeltPenSnds`, `Icons`, `TextureMaps` and `WackyBrushSounds` are identical, and so are KPD3.cfg's tool sound ids. Most other
archives differ in their art (the dialogs, the easel, the pickers). What the port had to follow:

- **`Tools/Tp.MHK`, the trays.**
  - The Sounds tray (`MBTN 678`) has no SOUNDS and MOVIES tabs (304, 305) and no movie buttons (306 to 310).
  - The Animations tray has no 3D and Regular tabs: `MBTN 18902` is missing.
  - The Grab tray (`MBTN 926`) has its first five buttons only, without 2.2.4's 3D object buttons (22355 to 22361).
  - The Backgrounds and Stickers tabs keep their messages but number their art differently.
- **`Easel.MHK`, the console.** It has no buttons 300 to 303 (Export to 3D, Flipbook, the undo and redo pair) or 1463, and adds `MBTN 76`.
- **`StartupMovie.MHK`, the start-up movie.** It is `tBMP 11000`, the whole title picture (the monitor and the logo, the children's
  bubble, the tools), plus two scripts on cel set 1000, which the archive does not hold. Their cels are the archive's one set,
  `tBMH 11000`, by number, placed by `REGS 11000` and `11001`:
  - Script 11000, 267 frames: the mixer and microphone moving, and each tool and can lighting up in turn. Its cels patch the
    picture, and most of its frames carry none, so the patches stay.
  - Script 11001: the children waving in the bubble (cels 8 to 25 at 754, 164), over and over.
- **New in 3X:** `About.MHK`, `COPYING.MHK`, `RPickBgSndDlg.MHK`.
- **Missing:** `Buttons(Interactive).MHK`, `Buttons(Original).MHK`, `Tools/Tp_Stickers.MHK`.

## The code against the 3D ports

- **`MHKPlayer`.** A script whose set is missing took its cels in order from its own set: the 3D scene libraries' form, where every
  reference is cel 1. A script that numbers its cels now takes them by number, from its own set or else from the archive's only one.
  The firehose's spray numbers its cels 1 to 14 in order, so it comes out the same either way.
- **`KPSplash`.** When `tBMP 11000` is a real picture (2.2.4's is a 28 byte stub), the movie is that picture, with script 11000's frames
  patched into it as they come and script 11001 looping in the bubble, for the length of script 11000 at its tempo (26.7 s).
- **Registration points (`KPEaselView`).** 3X's Easel `REGS` has one word fewer than its cels but still starts with the leading
  word, as 2.2.4's do. Without it every console cel sat one cel off; the paper texture strip drew a row above its cells. The strip's
  geometry now comes from its scripts' origins (3X's cells sit 10 points lower, at y 556).
- **The slide show console (`KPSlideListView`).** The lightboard's wells are at 161, 263 with a pitch of 123 by 117, 81 by 60 each,
  and its arrows come from scripts 5060 and 5063 (362, 149 and 362, 567). In the Saved Slide Shows tube the open show is red and the
  others green. The edit-transitions icon box sits under each well.
- **Dialogs.** The fields, pop-ups and lists placed over the dialogs' art are at 3X's places (Enter Name, Timer, Transition Sound,
  Pronounce, Login). The colour picker is 3X's 21-swatch grid. The Stamp Editor reads its palette from the art.
- **OK and Cancel.** In every edition's dialog data 1395 is Cancel (left) and 1396 is OK (right). Six handlers had them the other way
  round (Enter Name, ABC Text, Timer, Transition Sound, Background Colour, Slide Show options); they now use `KPDialogCancel` and
  `KPDialogOK`. The 3D ports carry the same swap.
- **Alerts (`KPAlert`).** 3X's frame tiles are TIFF, of other sizes (corner 209, top 103, bottom 123), and there is no `Buttons`
  folder: the buttons are drawn as rounded pills in the frame's colours.
- **The stamp panel.** It has a tab for each of 3X's 20 stamp sets (`RLIB_MAX_TABS` is 24, it was 16), in two rows once there are
  more than 12 (`RLibraryPanelTabRect`). A set name ending in a digit keeps it in the tab ("To1", "To2"), and sets cut to the same title take the second word's initial ("WrA", "WrS").
- **`hasThreeDToons`** (main.m) is whether `Toons/3D*.klb` exists. Without 3D toons:
  - The Animations tray is the regular toons' list alone.
  - The toon list has no tabs, and the toon panel has one tab and no handles.
  - File has no Export As Anaglyph or 3D Glasses.
- **Hidden without their data:** File > Choose Frame needs costume frames, and the debug layout's Movie button needs a Movies library.
- **The start-up movie's length.** 3X's soundtrack (tWAV 11000) runs 30.7 s, past script 11000's 26.7 s: the movie stays up until it ends.
- **The colour splat** (tBMP 7000, 64 x 62) sits at (53, 672), centred in the console's colour ring (its middle at 85, 703; it had been
  10 to the left and 11 below). **No page name** at the top of the Paint Zone: 3X's console has no plate for it.
- **The colour picker** is laid at its sprite's rectangle (BigPicker `tSCR 1502`, top left -14, 399), which runs past the console's foot, so
  the stage leaves it overhanging instead of pushing it back inside. The stage's "centre it" mark is (-1, -1), not any negative x.
- **The option row** takes its cells from its red frames' art (`tSCR 18008` on): 3X's row is at y 668, 2.2.4's at 660.
- **The firehose.** The jet (`Eraser.MHK` 3900) holds the whole extinguisher. Each frame is laid where its canister's red covers the
  console's (by overlap, not centroid), and the console's extinguisher (266) is hidden while it plays, so only one hose shows.
- **Read aloud.** Play reads the page's words with the Say It This Way spellings while Read Aloud Text is on, as UserDefaults.plist has it
  (Read Aloud Text Feature and Read Aloud Text During Slide Show, both 1). Say It This Way speaks in the chosen voice.
- **Fonts.** The menus, the dialogs' pop-ups and the Text tray's voice name are in Lucida Grande, as the system of 3X's day, not today's San Francisco.
- **Saving.** The page name dialog's OK brings the save panel down as a sheet of the console once the dialog is gone, also when the app has no
  main window at that moment; started inside the button's press, or as a window of its own beside the full-screen console, it never showed.
- **Carrying a cut piece** (scissors or glove) repeats CutShapeDragSnd until it is let go.
- **The wacky pens** stamp as the engine times them: Loops once a move, the Leaky pen every 40 ms (a blot that swells while the pen
  rests), Dot to dot every 400 ms, Poly a corner a second with the shape filled at every move; the Particle's fountain shows while it
  flies; Window, the Doors, Roof, Rainbow and Color tile are drawn at every move of the drag. See `docs/status.md`, its last section.
- **A toon's frame image** keeps its own copy of the PNG, so the tray's drag picture can be drawn after the toon is freed.
- **The firehose** sprays at the press: its jet is made once, while the console sits idle, and its canister fit runs over the red
  pixels only (the press had waited 1.1 s). **An imported movie** on the page draws its own frames, so it shows in full screen and in
  Play picture, which starts it from the beginning. See `docs/status.md`, its last section.
- **The app's name** in the window and the application menu comes from the bundle (`Kid Pix Deluxe 3X`).
- **The click test** checks the 3D toons, movies and frames only where the edition has them. It checks that 3X's Animations tray has no
  3D tab.

## Known

- With one tab, the toon panel's art still shows a second, empty tab shape.
- The port's menu bar is its own layout, as in the 3D ports. 3X's own (`English.lproj/Localized.rsrc`, `MENU` 128 to 146) differs
  from 2.2.4's:
  - Edit has a single Undo/Redo.
  - There is no Share menu.
  - Import says "Movie…" and has no Video Narration.
  - The Export list adds Flash and standalone page formats.
  - File adds Export to iMovie… and Export to iPod Format….
- No function map from 2.2.4 to the 3X executable has been made (`tools/variant/sigmap.py` would make one).
- 3X's registration, CD install and update windows are not ported.
- **Kid Pix 3D 2.2.3 and 2.2.4 updaters** (Mill installers; `tools/millpack/zp_tree.py` skips their empty tasks). 2.2.3 carries the libraries,
  the nibs and the 2015 executable; 2.2.4 (2018) only a new executable, the frameworks and plug-ins, a few nibs and the icons. Its i386
  code differs from 2.2.3's in four Objective-C methods, all in the Import and Export dialogs' accessory views
  (`RExportAccessoryViewController setInputOptions:`, `RImportGraphicAccessoryViewController getOutputOptions` and `setInputOptions:`,
  `RChooseFileDialogController imageFromKPXTemplateFileAtURL:`), and in 0x380 bytes of `__text` overall: no engine or drawing change.
