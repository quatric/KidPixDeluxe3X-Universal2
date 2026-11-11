# Port status

Ported: all 80 tools of the shell (every tool the 2.2.4 factory constructs, plus ColorCycle), the shell's paint,
object, document, export and slide show code, built as x86_64 + arm64 with `tools/test_all.sh` passing on both.

`WaterCleaner` needs no port: the tool-object builder (`FUN_000f2048`) and the factory (`FUN_000f9d5a`) never construct it
(`docs/engine-port-plan.md`, "WaterCleaner settled"). It is a name and a sound section only, like Confetti and Dots.

## Settled from the binary
Slide Show registry layout: `KPSlideShowRegistryParser`, `KPSlideParserDelegate` and `KPSlideOptionsParserDelegate` take every value from the
text of child elements (`parser:didEndElement:value:topElement:`; the start handlers never read the attributes argument), so the
shell's child-element layout is the original's. The slide parser keeps only `pageIndex`, `pageName` and `documentName`. Its options delegate (`FUN_001ddd6a`) keeps a page's `transitionName` and `transitionSound` (a name string), and matches `playSound`, `playSpeech`, `advanceType` and `advanceTime`: the original's transition, sound, audio and advance options are per slide, as the shell's now are. The shell's registry writes each page's own transition by name; it does not write `transitionSound`, as how the original turns that name back into a sound is not read.

`tSTL` styled text: the 48 byte record is decoded (`docs/engine-port-plan.md`, "tSTL record fields"). The colour words are copied raw
(`FUN_0018330e`), so on the original's i386 they are little-endian, which is what `QDTextEdit.c` reads and writes.

Anaglyph: the original's `AnaglyphGenerator` produces a difference mask and contains no red/cyan mix (`docs/engine-port-plan.md`,
"Anaglyph generator (decoded)"). The shell's red/cyan export is its own addition, labelled as such, not a port gap.

## Blocked by missing evidence (not by missing work)
The original cannot run on this macOS and no sample files exist, so these stay as the best reading of the binary:
- Slide Show registry: the `advanceType` value strings and sound references. The binary holds only the element names (`advanceType` is a
  name constant in `FUN_00007664`; the only related strings are the `ManualAdvance` menu items), so no value can be read from it.
- The microphone level scale (a runtime value of the audio capture, not in the code).

## Not ported on purpose
iMovie HD, DV and Slide Show To Go exports target applications and formats that no longer exist on current macOS.

## Checked, not open
- The "wire a saved document's blob into the text tool" and "real open and save panels" notes in `docs/engine-port-plan.md` are superseded:
  `editingStyleBlob` / `applyEditingStyleBlob:` and the `QDNav` open and save panels are in the shell (see "tSTL blobs in the shell's text tool").
- The original install (`kidpix3d-work/orig`) was searched in full: it holds no saved document, no `tSTL` resource, no slide show file and no
  `advanceType` value string (the name appears once, in the executable). The two evidence-blocked items above therefore cannot be settled from it.
- iTunes export: ported as File > Export Movie to Music (the movie is written to a temporary file and added to the Music library by AppleScript; untested, as the add needs the Music app and a library).

## Function count (`tools/porting_count.py`)
Of the 13,907 functions Ghidra found in the i386 slice of `Kid Pix 3D`, 179 are cited by address in `src/` and `tests/` and 407 in `src/`,
`tests/` or `docs/` (2.9%). The count understates the port: the port is a reconstruction of behaviour, not a function-for-function translation.
- 6,361 functions are under 64 bytes (thunks, accessors, `std::` template instances), 96 of them cited.
- 734 are Objective-C methods (the Cocoa shell, the slide show and registry code), cited by selector name, not by address, so counted 0 here.
- 7,062 others are 64 bytes or more, 311 cited. Many of these are `std::` and Carbon / QuickTime glue the shell replaces with the platform's own.
Small self-contained candidates still uncited (344 between 120 and 400 bytes, no calls) were sampled: the first ones are `std::find`
instances and a CFString-to-C-string helper, which a port does not translate.

## Video recording (RVideoRecordingWindowController, RCountDownViewController, QTECaptureDeviceList)

Ported onto HSQTKit (copied from HyperStudioAuthor-Universal2 into `src/HSQTKit`, QTKit over AVFoundation) as `src/App/KPVideoRecording.{h,m}`:
`KPCaptureDeviceList` (device list kept in step with plug/unplug, mirrored into the popups), `KPCountDown` (3-2-1, one tick a second; the tick after "1" ends it),
`KPVideoRecordingController` (record/stop with the original's flag word, temp `.mov`, preview, playback, Import, costume-frame guideline). File > Record Video…
Import copies the take to Movies/Kid Pix 3D (the original placed a `MooV` object in the page; the shell has no movie objects). Count-down, time labels, device menu and
window controls are tested (`tests/kpvideorecording_test.m`); the camera path itself is unverified (no camera here). The bundle now declares NSCameraUsageDescription.

Console buttons wired from the user guide's Paint Zone picture and the position of each button's art (`KPEaselView` hit map): 281 Save, 285 Create New Picture, 242 Print, 266 firehose screen eraser, 270 Go to Slide Show, 301 Flipbook (adds a slide), 239 Help (turns spoken help on and off), 222 to 225 and 267 as before. The play/stop pair (243, 244), 238, 300 and the projector buttons (302, 303) are not wired (later wired; see the button names below). The tool trays of Tp.MHK (MBTN 9383 for Text, 926 for the cut tools) show with their art; their buttons do not act yet.
A button's art can reach left of or above its script's rectangle by the cels' hot spots (the console's right-hand tool buttons by 7 to 10 pixels, the Grab and Text trays' Copy by 65, the login's pills by 17): every frame of a button is drawn from where its art begins and the button's rectangle moves with it (`ArtLead` in `KPEaselView`), so none of it is cut off.
The original's colour cursors (Data/General.MHK tCUR, `src/App/KPCursors`): 4124 byte 32 x 32 ARGB ones and the four 8232 byte two picture ones (chalk, crayon, marker, pencil) are read with their hot spots; the canvas shows one per tool (pencil, chalk, crayon, marker, eraser, stamp, bucket, spray can, text, scissors, mixer for the effect tools, crosshair for shapes, paintbrush for the brushes). The cyan parts of a tool's cursor take the drawing colour, as the console's brushes do. The pointing glove (10030) shows over the console's and the tray's buttons, outside the page. The 1 bit cursors (466 to 546 bytes), the other hands (10008, 10009, 10014, 10031), help and pin cursors are not used yet (the dropper's is, 10006).
The start-up card (`src/App/KPSplash`, Splash.MHK tSCR 1001, 72 frames, tWAV 1000) shows over the window when the resources are there and closes at its end or on a click or key; each frame stays the 90 ms of the script's op 4 (see "Script timing and sounds" below). KP3D_NOSPLASH=1 skips it.
The slide show console (Picker.MHK: tBMP 5000, MBTN 888, sounds numbered from 5000) opens from the paint console's Go to Slide Show button (270) in its own window via `KPEaselView slideShowViewWithResourcesPath:`; its buttons are named by ExtendedHelp.plist table 888: Go to Paint Zone 5567, Trash Can 1363, Create new Slide Show 1365, Play Slide Show 1370, Edit Transitions On 1530 / Off 1531, Print 1372, Save Slide Show 1373, Extended Help 1374 (turns spoken help on and off, the sounds in PickerHelp.MHK), Export to 3D 300, Undo 302, Redo 303, Import and Remove soundtrack 1521 and 1522, and the Slide Show Title plate 1463 (script 5225; it saves the show, as the guide's double-click on the title does); all are wired. The twelve slide holders are rows 8 to 19 of MBTN 888 (message 1375, slot 0 to 11 in word 8) and have no script of their own: `KPLightboardView` draws them.

The colour picker (Edit > Colors) shows the hexagon mask of BigPicker.MHK (tBMP 1500) filled with a generated colour wheel; the original swatch colours are not read from the archive, and the picker is not yet tied to the console colour wheel.

Dialogs: `KPEaselView dialogViewWithResourcesPath:name:` loads any of the original dialog archives (EnterName, EnterSnd, SlideShow, TimerSettings, TransSound, RDlgLogin, RFlattenDlg, RPickBgColorDlg, RPronounceDlg, RABCTextDlg, StampEd, PickerUndo) as a view of the lowest tSCR with the first MBTN as buttons. The picture is every script no button uses, drawn at its rectangle, so the panel shows whole. They line up since `REGS` hot spot tables with one leading word (13 cels, 14 words) are read with that word skipped. SlideShow and TimerSettings still draw a few state variants stacked and run past the bottom, and none of them is opened by the app yet.

Edit > Alphabet Text… opens the original RABCTextDlg (OK 1395, Cancel 1396) with an entry field over its white box; OK sets the Letters brush's text.

The colour wheel at the console's bottom left has no MBTN record; a press on that part of the picture (`pictureHandler`) opens the colour picker. With the hot spot fix the eight tool wells show their icons.

File > Slide Show Timer… opens the original TimerSettings dialog (arrows 1410/1412 step the seconds, OK 1395 saves the interval, 1462 applies the seconds and the way to advance to every slide). Its five radio buttons, top to bottom as the guide lists them, are After [Number] Seconds 1407, On Mouse Click 1408, On Pressing Any Key 1409, When Text Reading Finishes 1411 and When Music or Sound Ends 1470, the chosen one in its chosen art (MBTN word 3, `KPEaselView chooseMessage:among:`). A slide's Page Advance Options bar opens it for that slide, and OK sets the slide's seconds and way (`KPSlideShow advanceAtIndex:`, kept in the private kADV 1 resource; the registry's advanceType stays "timer", its other values not decoded). The player keeps a slide its seconds, waits for a click (a double click stops the show) or a key (any but Escape), or keeps it for its sound's length (its seconds without a sound or with sounds off); text reading keeps the seconds, as the shell keeps no text with a slide.
- File > Slide Show Transitions… opens the original TransSound dialog art with pop-up menus over its Transition and Sound fields (picture grids and Preview not ported).
- The console Save button first asks the page name (EnterName art with a text field), which becomes the save panel's default name.
- File > Flatten… (RFlattenDlg art): both choice buttons bake the placed 3D objects into the painting; File > Slide Show Background Color… (RPickBgColorDlg, swatch colours sampled from its art) sets the player's letterbox colour; console 243/244 play/stop (by their art; now Play picture, see below).
- File > Stamp Editor… (StampEd art): 128 px bitmap at 2x with pencil, brush, eraser, turn, flip, undo, restore, 6x13 swatches read from the art; OK sets the Stamp tool's picture. Tool identities by art only.
- Console buttons checked against the original's own names (ExtendedHelp.plist gives each row of MBTN 75 a help id, Localizable.strings its HintStrings and HelpStrings): 238 is the Paper Texture Canister ("Click to change the paper texture. Use Chalk, Crayon or Marker to see the paper texture when you draw."), not a size slider; 243 and 244 are Play picture and its stop (the page's animations, sounds and movies), not the slide show; 300 is Export to 3D, not the glasses. 238 unrolls the canister's film strip (script 1055, the original's `FUN_0005949c` / `FUN_0009013c`: the page opened is the texture over 7) with seven swatches a page (tBMP 17021 to 17041, palette 17000, cells 1057 to 1070 with the chosen one in red, arrows 1071 and 1074); a pick sets the texture map Chalk, Crayon and Marker draw through (TextureMaps.MHK 12300 + n, 0 none). 243 plays the page's sounds mixed, the stop square up until they end; 300 exports the anaglyph picture. Create New Picture (285) and Quit ask about saving a changed page in the original's words (RDlgWarnings.AboutToCreateNew, FileStrings.SaveChangesPrompt) in its blue alert.
- File > Say It This Way… (RPronounceDlg: speaks both boxes with the system voice, Enter keeps the pair in the Pronunciations default, which the Text tray's Read out loud puts in) and File > Login… (RDlgLogin: a user list in the KidPixUsers default, Go sets KidPixCurrentUser).
- File > Slide Show Options… (SlideShow art, both stacked cards drawn): Play Sound and Play Text ticks keep the Slide Show Sounds and Read Aloud preferences.
- Text tray (MBTN 9383), by the help names of ExtendedHelp.plist and where each button sits: the font name (210) pops up the original's fonts and its arrows (200 up, 201 down) step through them; the size box (211) pops up sizes and its arrows (202, 203) step the size, of the open text or else of the next box (`KPCanvasView nextTextSize`); bold, italic, underline (207 to 209); left, centre, right (204 to 206); Cut, Copy, Paste of the selected text (240 to 242, `KPCanvasView copyText:` / `pasteText`); Read out loud (232) speaks the open text, else the page's text objects, with the Say It This Way pronunciations put in, in the voice the voice list (231, its arrows 236 and 237) chose (the KPReadAloudVoice default). The three fields show the font's name in its own face, the size at the caret and the voice's name (`KPEaselView setLabel:inRect:forMessage:`, the fields measured on the tray's art).
- Grab tray (MBTN 926), by its help names: the scissors (22300, the Cut box tool); the grab hand (22301, `grabHand`: a press drags a placed object as Command does and paints nothing); Cut, Copy and Paste of the lifted piece (22352, 22350, 22351; Paste holds the pasteboard's picture for the next click to lay down); Select next and previous object (22355, 22360); Bring to Front, Send to Back, Bring Forward, Send Backward (22356 to 22359) reorder the chosen placed object, an undo step; Make Sticker (22361) turns the lifted piece into the Stamp tool's picture. Make Sticker and the select and order buttons share one place on the right panel (its slot covers the select column and the first order button), so the scissors show Make Sticker and the hand shows the others (`showGrabTrayButtons`).
- Eraser tray (MBTN 18500): the Big Eraser (row 0, "erases everything with one click": `bigEraser`, the next press clears the page as one undo step) and the Mini Eraser.
- Backgrounds tray (MBTN 9384, shown by console 224): tabs BACKGROUNDS (the Backgrounds libraries), PROJECTS (the Idea Machine pages), MAPS (beeps, no map art), by the three categories of Backgrounds.plist. Tray 9385's STICKERS and FLAGS tabs open those libraries.
- The library trays (Backgrounds, Stickers, Animations, Sounds & Movies) are laid out as the user guide's Using Libraries pictures show them: the list of categories (one library each) in the field under the tabs, its name drawn in the field, a press on it listing them and its arrows stepping through them (MBTN 18900 under the 3D animations' short tabs, 18901 under the others'; messages 18801 to 18803); the chosen library's items in one row of cells after the panel's buttons (seven for Stickers and Animations, six after the Backgrounds tray's Trash Can column, five after the Sounds and Movies panels' buttons) with the row arrows and number at the end, as the tool trays' option rows; and the name field under the row (Tp.MHK 18037, `KPEaselView optionNames`) with the chosen item's name. A press on an item uses it (a background goes on the page, a sticker or stamp goes to the Stamp tool and the tray stays up). This replaces the old two-row grid and list drawn over the console, which ran past the tray's bottom and under its row-arrow strip.
- Sounds & Movies tray (MBTN 678), by its help names: Record (201), Stop (202), Play (203), Delete (208) and Save (207) drive one take (`KPInputDeviceFile`, a 44.1 kHz mono file in the temporary folder; Save puts it on the page as a sound object); Remove sound from page (211) drops the last sound object; Import from iTunes (213) is the Add Sound file panel; REC (309) and FRAME (310) as before. The tray's buttons come in three groups (MBTN s[14]: 1 the sound buttons, 2 the open recorder, 3 the movie buttons, 0 the two tabs) and the easel shows one at a time (`trayGroup`): the console's Sounds & Movies button opens it on the SOUNDS tab with the sound libraries (Libraries/Sounds, their tTHM thumbnails and tATX names) in the tray's list and row, and a pick puts that tWAV on the page as a sound object and plays it; Open and Close Sound Recording tray (200) swaps in the recorder, which takes the row's place; the MOVIES tab (305) lists the movie libraries, and a pick plays the movie in the movie window, as Import movie file (308) does with a file of the user's (the shell has no movie objects on the page). Make video background (307) only beeps.
- Edit > Eye Dropper (Command-I): the user guide's Color Picker dropper; the next press in the picture takes the colour under it (white over nothing), `KPCanvasView.eyeDropper`; while armed the cursor is the original's dropper (tCUR 10006, found by its picture), and the tool's cursor returns after the pick.
- Dragging a placed 3D object (Command-press) shows the original's grab hand (tCUR 10009, by its picture) and the tool's cursor returns on release (`KPCanvasView.grabCursor`). The hand (10008), help (10023) and microphone (10021) cursors are in the cursor table but nothing uses them yet. Trays 9385 and 678: no code or plist in the install names them (searched the decompiled functions for the ids), so they stay unwired.

- Slide show console (Picker.MHK), all 16 buttons now act: Save 1373, Print 1372 (one slide a page), 300 export, 1530 / 1531 / 1371 the Edit Transitions switch (ON light, OFF light, the slider toggles; see the slides area below), 1521 / 1522 soundtrack import and removal, 1463 slide list, 1363 trash, 1365 new show, 1370 play, 1374 help, 5567 back to the Paint Zone, and the blue pair 302 / 303 as undo and redo of the slide list (`KPSlideShow` `undo` / `redo`, 20 deep, one step for a set-all-times edit; tested in `tests/slideshow_test.m`). Their jobs come from the user guide's picture and the art, not from the binary.
- `RBubbleCleaner` (the one class name in the binary with no counterpart here) has no vtable of its own: its typeinfo is referenced only by exception type tables, nothing constructs it. Nothing to port.
- File > Slide Show Click to Advance: the player stops running the slides' times (`KPSlideShowView.manualAdvance`); a click, Space or an arrow changes slide and a click on the last slide ends the show. This is the "mouse click" way to advance the Timer dialog lists; key, text and sound advance are still not supported.

## What is left (879 functions, 93.7% cited)
`tools/gen_vm_ports.py` turns 3,480 functions into operation-table rows; the 879 it still skips (`VMREASONS=1` lists why) are 153 with
decompiler artifacts (`unaff_`, `extraout_`, `stack0x`, floating-point `double`), 134 with statements outside its grammar (Carbon, CoreFoundation,
AudioConverter, ATSU and QuickTime calls with computed arguments, switch-table labels), and a tail of odd operands. Sampled by size, the smallest
are stack-argument thunks (`_ATSUSetLineControls` over `&stack0x0000000c`), indirect-jump trampolines the decompiler could not resolve, and
`CONCAT44` register artifacts; the shell replaces the platform calls with AppKit, AVFoundation and CoreText. A try at renaming `*Stack_*`
arrays to `local_` names lost 25 ports and was dropped.

## Note on the function count
`tools/porting_count.py` counts only functions cited by address, so it understates what is reconstructed. Example: the six 409-byte functions `FUN_00017400`, `FUN_00017f8a`, `FUN_00018cf2`, `FUN_0001987a`, `FUN_0001a614` and `FUN_0001c0a0` are the per-effect row loops of the warp effects (each calls one mapping function and shares the same copy loop); the effects they serve are in `src/Effects/KPWarpEffects`, with the mapping functions cited in `docs/inventory.md` (for example `FUN_00017644`, `FUN_00018f36`). Of the uncited functions that remain, the call-free ones read in the latest passes were mostly `std` templates and field initialisers; the real remainder is object methods that need their classes reconstructed first.

Shipped look: the window shows only the original console (Easel.MHK) on a black stage and starts in native full screen, with the Splash.MHK card over the whole screen while it does. The button rows, tool strip, colour well and status label are the test harness: they stay hidden unless KP3D_DEBUGUI=1 (the self test, demo and click test modes turn them on by themselves). The 1024 x 768 console is centred at its own size, not scaled to the screen.

## Start-up movie (found, not played yet)
`Data/StartupMovie.MHK` (52 MB, KPD3.cfg `[StartupMovie]`) is the opening animation. It is not a movie file: tSCR 11000 is 267 frames of tool props (mixer, microphone, brush, glue, spray can) at 1024 x 768, tempo 100, and tSCR 11001 to 11012 are twelve more sprites over the same cel set (tBMH 11000), with tWAV 11000 (30.6 s at 22050 Hz). The page object (`FUN_00087134`, `FUN_00087bc8`) draws them over `StarySky` and chains them: each sprite is created with the completion callback `FUN_000878c0`, which runs the next of 11 steps (step 0 is the Splash card, sprite 1001; step 2 starts tWAV 11000). The order, start offsets and tempo to seconds are not settled, so the shell does not play it yet.

The splash card runs at 90 ms a frame (its op 4), with its sound starting at frame 26 where the script's sound op sits. `KP3D_UITEST=1` (with the shipped layout) sends a press and release at every console button and prints the ones that do not arrive.

## Start-up movie (played)
`KPSplash` plays `en.lproj/Data/StartupMovie.MHK` after the Splash card (skipped by `KP3D_NOSTARTUP`, the Skip Startup Movie preference 104, or a missing archive): the master script 11000 is the clock (267 frames) and the sprites are chained by their lengths as the original's page object does (11002, 11005, 11004 the logo, 11007 + 11011 with the still props 11006 / 11010 and 11003 / 11001, 11008 + 11009, 11012), which adds up to 264 frames. The sprites sit at their script rectangle's origin (`MHKPlayerOrigin`) and hold their last frame; tWAV 11000 starts with it. The rate is the scripts' op 4, 100 ms a frame (`KP3D_STARTUP_FPS` overrides), which ends the picture near the sound's 30.6 seconds. The sky behind it is a flat dark blue, not StarySky; the stage is shown at 1024 x 768 centred, not scaled up.

The stars of StarySky.MHK (tBMP 6000) are now the stage behind the console (`KPStageView`) and behind the start-up movie, which is scaled up to fill the screen; the page itself starts blank instead of holding the stars, as in the original's screenshots.

Start-up movie layering: the master 11000 is the props layer and is drawn last, in front of the monitor sprites, at its rectangle's origin (0, 20), which is where its tools line up with the still props of 11010 (checked by shifting the alpha masks against each other); before, it was drawn first at (0, 0), so the mixer sat 20 px high and the tools that light up were hidden behind the monitor.

## Console fixes after the first play test
- Buttons: the three frames of a button's script are its states; the middle one is the raised button at rest (the outer two have the inset bevel of a pressed one, compared against the original's screenshot), so it is the resting art and the first frame of the pressed script the pressed art. Scripts of four or more frames (the firehose, 1089 / 1090) are animations: pressing plays the extend script (hose out), releasing plays the retract one back to rest, ending coiled at the canister.
- The undo guy: Easel.MHK 1094 is his face over the pod's ball and 1095 to 1115 his moves, one picked at random (with its sound op, tWAV 1000 + argument) on each undo or redo press (`playUndoGuy`).
- The stop square (244) is hidden until a slide show plays, so the play triangle (243) shows; the colour well's splat is tBMP 7000 tinted with the current colour (`setSplatColor:`, followed by KVO on the canvas colour).
- Tool trays (Tp.MHK, `KPToolTrayTables`): Draw 18400 (four brushes and the line and shape grid) + 18200 (the line thickness), Paint 18000 + its options + 18200 (round sizes), Mix 18600 + 18200 (the effect size), Eraser 18500 + 18201 (square sizes) or 18202 (round) + 18203, Fill 18300. The app starts on Draw. The brushes are drawn in the current colour (cyan art, like the splat) and the art's pure green is a colour key. Which brush each button picks is by the pictures only (Draw: pencil, chalk, crayon, marker, then the grid in columns: line over curve, box over filled box, oval over filled oval, polygon over filled polygon, with the tall squiggle a pencil line; the pencil is a solid round line the brush size across, 3 pixels at the least; Chalk, Crayon and Marker draw through the paper texture the canister picks (none at the start), the pencil never; Paint: the brush, the Sound Art tool, the spray can, each with its own options beside the sizes 8, 18, 32: the brush's Show Realistic Paint options (18001's first: the real brush, the bristle and extrusion brushes and the sixteen real-media brushes CustomBrush1 to 16) and Show Wacky Paint options (the pen tools), the Sound Art tool's Paint with voice and mouse and Paint only with voice (18002: the ten voice brushes and the ten touchless ones), each an option row of the tools' pictures in Icons.MHK (tBMP 3500 + the engine's tool index; the Airbrush of the realistic ones is left to the spray can and the Poly pen to the Draw tray's polygon); the spray can's Paint Shapes and Moving Paints (18003) are not known, so it shows none). Eraser is 18500 (Big and Mini) with the Eraser shape buttons (18203, by their pictures): the circle, round with 18202's sizes, or the square, with 18201's; the square eraser lays square ends square to the page (a press without a drag erases a square), the round one round ends. Mix 18600's Mega Mixer and Mixer Wand bring up a row of their effects, each the butterfly as that effect leaves it (its picture in Icons.MHK, see below), and take the effect last used with that mixer. Fill 18300's buckets bring up the solid fill and the one-colour patterns (tBMP 20500 on), the 48 blends of the 'grad' table (drawn from its stops; the archive's swatches are not in the install) or the 49 multicolour patterns (20400 on). Rubber Stamp is 18700 + 18202 (sizes): the library's name in its field (a press on it lists the libraries), the arrows step through them (RStampSets keeps the stamp picked in each), the pencil opens the stamp editor, and the library's stamps fill the option row; the Stickers tab's stamp button goes there too.
- The option rows (`KPEaselView setOptions:firstSlot:chosen:`, the user guide's Paint Style Options, Single Color Pattern Option, Mixer Effect Preview and Rubber Stamp Preview): 56 x 56 cells every 63 pixels from x 434 at y 660 (Tp.MHK's cell rows 18015, 18020, 18019, 18023 for 7, 6, 5 or 4 cells), the chosen one in its red frame (18008 to 18014), the row arrows (18028 to 18033, dimmed 18275 and 18276 at the first and last row) and the row number in its box (18277). The sizes, the paint modes, the mixers, the eraser buttons and the grab tools show their chosen state (the button's s[3] art: the lit green dot, the framed mode, the turned mixer). The console's Animations button opens the Animations tray (18902's 3D and 2D tabs over 18900 or 18901, a list of libraries and its arrows): the 3D tab lists the 3D toon libraries and a pick puts the toon on the page; the 2D tab lists the regular toon libraries, whose picks play in the toon window (the page takes only 3D toons), and a last Movie Tools list of the 20 animations of Anims.MHK, which a press on the picture then plays. Table 18003 is not wired yet.
- The login box (RDlgLogin) comes up after the opening unless Loginless is on (it now defaults to off). Its table 778 reads Done, Add, Delete, Quit: Done (or Return in the name box) makes the chosen or typed name the current user, adding a new one to the list, and Quit leaves Kid Pix.
- The opening runs card, start-up movie, login. A click or key moves on to the next step (card to the movie, movie to the login, which stops the movie's soundtrack); `KP3D_NOSTARTUP` and the Skip Startup Movie preference skip the movie. The spoken countdown that was here ("Sequence start.", 10 to 0, "Ignition.", text to speech from a user's description, with no art or sound of its own) is left out. In the movie an empty frame keeps the frame before it on screen. The mixer and microphone (the master) come in with the logo, once the props have landed. The saucer, the flying props and the logo give way to the still props when the logo implodes into the stage. The firefly, whose cels carry the finished stage, flies once the stage is up, before the fireworks. The stage is drawn over the still monitor, whose screen would otherwise tint it and leave the firefly's patch of stage showing. The shrinking scene (11008) plays alone, with the saucer leaving (11009).

- Brush icons of Tp.MHK: every frame of their scripts has two cels, the finished red picture (cels 199 and up in Tp.MHK's set 18000: lid, wooden cone, ferrule, shadow, real alpha) and, over it, a cyan copy of the part that takes the colour on a green key (cels 59 and up). The cyan one is a mask, not art: drawing both and keying the green hid everything outside the mask. The tray now draws the picture layer alone (`MHKPlayerDrawFrameBase`) and recolours its red parts with the current colour (`RecolouredImage`: shading from the red channel, highlights from the others; whites, greys, yellows and pinks stay). The Draw tray sits on backdrop 18044 (a pod behind each brush). The default colour is green. Building a button no longer decodes its set once a frame (one player a script), which had made switching trays take seconds.
- The login is a screen of the stage (`KPStageView showOverlay:`: the console hidden, the dialog art centred over the stars at the console's scale), not a window; only the debug layout still opens a panel. `KP3D_LOGINSHOT=file.png` saves it as a PNG. Its Done, Add, Delete and Quit pills draw whole; the blue focus frames of the list and the name box (scripts 7602, 7603) are left out, as the real fields draw their own.
- Dialogs come up inside the app's window, never in windows of their own. The original's dialogs (Page Name, Alphabet Text, Slide Show Timer, Transitions and Sounds, Background Color, Flatten, Stamp Editor, Say It This Way, Slide Show options) are `KPDialogPanel`s: on the stage their art is shown over the dimmed console at its scale (`KPStageView showDialog:`, a shade taking the clicks under it) and `close` takes it down; the blue alert (`KPAlert`, the save questions) does the same and runs modal on the window. The colour splat pops out of the wheel inside the window (a press beside it puts it away), and the movie and toon players and the Slides list are shown there too, closed by a press beside them. The system's Open and Save panels, the standard alerts, Preferences (with a Done button) and the Choose File, Frames and Video Recording dialogs come down as sheets of the window (`KPSheet.h`). The slide show plays inside the window too, filling it (`KPDialogPanel.fillsWindow`), its Previous, Stop and Next bar laid over the bottom of the show (`KPSlideShowControls detachBar`) instead of a floating panel. Only the debug layout, which has no stage, still uses panels and the player's own window.
- The flattened picture (slides, image and movie exports, Flatten, the mixer previews) now has the page's background picture under the paint; before, a background that no effect brush had merged in came out white.
- The colour-taking cursors (Pencil, Chalk, Crayon, Marker) are built cleanly: the colour part's edge, its cyan blended into the green key, is unmixed by how much art each pixel holds and laid over the tool by that much. The silhouette's smoothed edge is told apart from the tool on un-premultiplied colour (it is white at a low alpha, and the light, nearly grey pixels next to it), so no grey or pink specks ring the pencil, instead of the blend's green showing as specks, and the marker's own green ink takes the colour as well, so no green rim shows.
- The slide show console's big screen is the slides area of the user guide's picture (`KPLightboardView` in `KPSlideListView.m`): twelve numbered holders four to a row (Picker.MHK 5058), each slide's picture in its holder's well and its name under it, else its time ("Empty Slide" past the last), the chosen holder framed green (5092 + slot) with the Load Picture icon at its corner (5068 + slot less the yellow frame 5080 + slot), the holder under the pointer framed yellow, the insertion line of a dragged slide (5046 + slot) and the Show Next Row arrows (5060 / 5063, dimmed 5067 / 5066) when there are more than three rows. Clicking chooses a holder, a double click opens the slide in the Paint Zone, dragging moves it, Trash and Delete remove it, the arrow keys (Command for the first, last, leftmost and rightmost) move between holders, and Load Picture puts a picture or Kid Pix document into the chosen slide or after the last one. It replaces the floating Slides list on the console (Show Slides… in the menu still opens the list). The Edit Transitions switch (ON 1530, OFF 1531, the slider 1371 between them toggles) puts each slide's option buttons on its holder, as the guide's "Customizing options buttons appear on each slide": the Transition Effect Options arrow at the holder's left (5131's arrows, pressed 5132 + slot), the Page Advance Options bar under the well (5105's bars, pressed 5106 + slot) and the Audio Options speaker at its end (5118's, pressed 5119 + slot), held pressed while the button is down; the bar opens Advance to Next Slide for that slide (its seconds, OK sets them), the arrow Transitions and Sounds for the transition into that slide (its list starts with Slide Show's Transition; OK sets the slide's, Apply to all slides makes the choice the show's and clears every slide's own), and the speaker the Slide Show options for that slide (OK gives it its own Play Sound and Play Text, `KPSlideShow audioAtIndex:`, kept in the private kAUD 1 resource; Apply to all slides makes them the show's and clears every slide's own); the player plays a slide's sound by its own Play Sound, else the show's. A slide keeps its page's words (`KPSlideShow textAtIndex:`, the canvas's `textToReadAloud` when Add Slide, Replace Slide or Load Picture makes it, kept in the private kTXT 1 resource); the player reads them aloud when the slide comes on if its own Play Text is on, else when the show's (the Play Text preference) is, in the Read Out Loud voice with the Say It This Way pronunciations put in, and a slide that advances When Text Reading Finishes waits for the reading's end, then plays its transition out. A slide's own transition (`KPSlideShow transitionAtIndex:`: a transition, No Transition, Random, or the show's) is kept in the private kTRN 1 resource of the saved show and by name in each registry page's transitionName; the player (`KPSlideShowView currentTransition`) and the movie export play out of each slide the next one's own, else the show's. 5104 (arrows, bars and speakers on a 123 x 117 grid) and 5144 to 5179 are laid for other holder grids and are not used. The switch shows its side (`KPEaselView setMessage:restScript:`, the last frame of the script that turns it that way): ON lit (5031) or dim (5032), OFF lit (5266) or dim (5265), the slider's knob left (5268) or right (5269); the slider's sliding animation is not played. A slide with its own transition shows that transition's picture from the original's picker (GFXTransitions.MHK tBMP 7500 + its place, No Transition and Random included) fitted in its arrow's dark box (25 x 20, 5 and 10 into the arrow); a slide on the show's transition keeps the plain box. A slide's name (`KPSlideShow nameAtIndex:`, kept in the private kNAM 1 resource and the registry page's name) is the picture's: the page's file name once it is saved or opened (or the slide's, when a slide is opened in the Paint Zone) for Add Slide and Replace Slide, the file's for Load Picture. A new picture for a slide (`replacePageAtIndex:withImage:`) keeps its time, sound, name and options. The dialog's Sound list for a slide starts with Slide Show's Sound and sets the sound of the transition into that slide (`transitionSoundAtIndex:`, kept in the private kTSN 1 resource; the player plays the next slide's own, else the show's). Blank slides: Load Picture into an empty holder past the next leaves the holders between as blank slides (`isBlankAtIndex:`, `addPage:seconds:atHolder:`), drawn as empty holders and chosen as one; a picture loaded into one fills it. None follows the last slide (removing or moving slides drops them). They are saved as a page with no tBMP and 0 seconds, and in the registry by the pages' index; the player, the movie export and printing skip them (`slideShowWithoutBlanks`), as the guide's "the slide show will skip them". Not yet: a sound for a click on a holder (no script of the holders' names one). The slides area's and the tube's sounds are their scripts' own (a script's sound argument + 5000, as the buttons'): the row arrows (pressed 5061 / 5064) and the tube's cartridges (pressed 5010 + 3k) 5003, the tube's arrows (5218 / 5221) 5011, the tube rolling (5238 / 5239) 5014 (`KPEaselView playArchiveSound:`). The Saved Slide Shows tube (`KPSavedShowsTube`, the original's list of `FUN_0007b5f4` on the class of `FUN_00029246`, whose items are script 5009 and frame 5239) lists the current user's saved shows four at a time at 287 + 102k, 653: the cartridge at rest (5009 + 3k), green for the open show and while pressed (5010 + 3k), yellow under the pointer (5011 + 3k), the name on its bar in Lucida Grande 11; the arrows at its ends (5217 / 5218 / 5219 left, 5220 / 5221 / 5222 right: at rest, pressed, dimmed) move it a show and dim at the ends (5224 and 5223, which had stood for the dimmed ones, are the trash can's 16-frame animation and the bubbles over the title plate, which had shown as a row of green blobs at the top of the console; the right arrow had not shown at all), and a click opens the show. Saving a show adds it to the current user's list (the KidPixSavedSlideShows default: user name to paths; files gone from disk are dropped), and the login's Done shows the new user's list. Where the original keeps its list (the iterator `FUN_000c7812` over `FUN_0000fbf8`) was not read, and when the arrows move it the tube rolls first (5240 to the left, 5241 to the right, at 12 frames a second: the cartridges without their names, half a step along); 5231 to 5237 (other icon layouts) and 5242 / 5243 are not used. The title plate shows the show's name once it is saved or opened, and the field between the music notes the soundtrack's name or No Sound. Tested in `tests/kpeasel_test.m` and the click test (loading a picture).

## Hover, tray sounds and the name fields
- The pointer over a button plays its MBTN record's s[10] script (the original's enter handler `FUN_00072c66` starts it as a sprite, the leave
  handler `FUN_000724f6` takes it down; `FUN_00032f20` hands s[10] to 13 to that object): the console's ovals swell (Easel.MHK 1005 and on, silent)
  and the tray tools wiggle (Tp.MHK 18062 and on, each with its sound), once, holding the last frame until the pointer leaves. A held, turning or
  chosen button keeps its own art.
- Tray buttons play their pressed script's sound (Tp.MHK's sounds are numbered from 18000: the pencil's press is 18005, its hover 18006), and
  when the console comes up after the login (or after the opening when there is no login) the tray's tools turn over into place with their
  rest scripts' sounds (18004 pencil, 18007 chalk, 18010 crayon, 18013 marker). Hover and turn sounds each get a player of their own so they
  mix. `KP3D_SOUNDLOG` logs every sound played with its caller; `KP3D_AUTOLOGIN` presses Done a second after the login opens.
- The option row's name field (the sticker's or toon's name) is centred in its art's dark inside, measured from the art, with its capitals
  centred; the library name fields over the list and the stamp sets are centred too.
- The Hebrew Alphabet Pack's `Hebrew.klb` is a tenth stamp set (see `tools/millpack/README.md`).

## Play picture
- The console's Play (243) is the original's playing state (`FUN_00055954`, stopped by `FUN_000555d0`): in the shipped window the console is
  hidden and the page alone fills the stage, as large as fits on black (`KPPagePlayView`), its placed 3D toons animating and its sound objects
  mixed and played once; a press or a key brings the console back. The debug layout, which has no stage, only plays the sounds with the stop
  square (244) up. `KP3D_PLAYTEST` places a 3D toon, presses Play and checks the console goes, the page animates and a press stops it
  (`KP3D_PLAYSHOT` saves a frame of it).

## Paper textures and the pen cursors
- The paper textures (TextureMaps.MHK, 720 x 542, the original's page) are stretched over the page: the shell's page bitmap is twice as
  fine, so they were laid down at half their size and repeated across the page.
- The two-picture cursors (chalk, crayon, marker, pencil) read their first picture at +32, after its 8 byte size record (it was read at +40,
  which put the pencil's wood and outline two pixels left of its lead). A hot spot on the white silhouette's edge, which is not drawn, moves
  to the nearest pixel of the tool: the pencil's (2, 30) is (2, 28), the tip of its lead; the marker's (8, 30) is (8, 29).

## The texture strip over the page, and the Flipbook counter
- The Paper Texture Canister's strip (KPStripRect, 394...933 x 499...633) reaches over the page, which lies above the console, so while it is
  out it has a view of its own over the page (`KPStripView`): it draws the strip and hands the presses on it to the console.
- The Flipbook button (301, Add to Slide Show) shows the user guide's numbers on the band of its can ("The last number on the Flipbook button
  shows how many slides there are in the current Slide Show, and the first — the number of the current slide if you are editing it"):
  "current of slides" in small dark grey letters, as the original's console shows it ("0 of 0"): the current slide is the one opened in the
  Paint Zone, 0 otherwise; a new picture or another show drops it.
- Kid Pix 3D's Paint Zone writes the page's name on a plate at the top of its console picture. 3X's console picture has no plate there, and
  3X shows no page name on it (the slide show console's title plate, which 3X does have, still shows the show's name).
- The colour wheel's splat picker comes out when the pointer comes over the wheel, as well as on a press.

## The spray can's rows, the gallery's pictures and names, the voice dot, the stamp editor
- The spray can (the bunny can) brings up its two modes (Tp.MHK 18003: 18007 Paint Shapes, 18008 Moving Paints), each with its option row:
  Paint Shapes the 15 sets of Cyclic.MHK (`[Cyclic]` of KPD3.cfg; tBMH 24000 + 100 n: balloons, cones, bugs, candy, eggs, eyes, hearts,
  jacks, hashes, footballs, holly, flowers, stars, dollars, potatoes), whose pick makes the stamp lay a random shape of the set at each step
  (the engine's CyclicBitmap, `stampCels`); Moving Paints the 20 animations of Anims.MHK (`[RSprayPanel]`), whose pick plays that animation
  where the page is pressed (the movie tools). Each set's largest cel is its picture.
- The Realistic Paint pictures (Icons.MHK 3500 to 3519) are 8-bit greys, their pads' coverage (white on black): they are shown dark on white,
  as paint on the paper. The other pictures (3520 on) are 32-bit colour and shown as they are.
- The Text and Grab trays have no option row: the last tray's row no longer stays up behind theirs.
- A library tray's name field under the row comes up with the first pick, not before.
- The voice brush's dot (FUN_00123c7c) is sized in the original page's pixels: on the shell's finer page it and its scatter are scaled up
  by the page's pixel scale (a quiet voice laid a hairline of one-pixel dots).
- The Stamp Editor paints the stamp's own 32 x 32 pixels, each an 8 point cell of a light grid: the pencil one pixel, the brush 3 x 3, the
  eraser 5 x 5, along the line's pixels, without smoothing (it had fitted the stamp into a 128 pixel bitmap and painted smoothed lines).
- The cut tools (box, oval, freehand, and the cut shapes): the piece lifted out floats where it was cut, drawn over the page in a dashed
  outline (and in the flattened page: slides, exports, the mixers' previews); a drag on it moves it, a press off it puts it down there (and
  a cut tool starts a new cut from that press), as does taking another tool. A pasted piece floats in the middle of the page. Moving is part
  of the cut's undo step: an undo (or Clear) lets the piece go and the picture comes back as before the cut. Before, the lifted piece was
  not shown and a click laid it down centred on the click.

## Script timing and sounds as the engine's sprite step reads them
The engine steps a `tSCR` in `FUN_00161d4b`; what it does there now drives `MHKPlayer` (`MHKPlayerFrameDelay`, `MHKPlayerSoundsAtFrame`,
`MHKPlayerSoundBase`, tested in `tests/mhkplayer_test.m` against the original's archives) in place of the shell's guesses:
- op 4 sets the sprite's delay, and the sprite's next step is due that long after this one on the engine's clock, which is
  `Microseconds / 1000` (`FUN_0023e2ac`): milliseconds a frame. A new sprite starts at 100 (`FUN_00161700`). Of the archives' 2,570
  scripts, 2,311 ask for 100 and 252 for 66 (Anims.MHK, Buttons.MHK, StampEd.MHK); BigPicker's opening 1500 asks for 30, Splash 1001 for
  90, Picker 5247 for 200, Tp 18376 for 500 and Tp 18274 for 3000. The start-up card had run at a guessed 15 frames a second (it is 11), the
  colour picker's opening at 10 (it is 33), the movie tools at 12 (10 or 15 by their set), the console's animations at 11 (10).
- op 3 plays the tWAV numbered argument + the script's second word, its cel set (`*(script + 2)`): 1000 in Easel.MHK and Splash.MHK, 5000
  in Picker.MHK, 18000 in Tp.MHK, 1500 in BigPicker.MHK, the set's own number in Anims.MHK. The shell had a base written in at each
  caller; it now takes it from the script. Its second argument is the channel (1, or another flagged 0x8000). It plays when the step reaches
  it, so in the frame after the last frame end, and every op 3 plays: 55 movie tool variants cue two or three sounds along their path (the
  balloons' pops), where the shell played `tWAV <script id>` once at the start.
- The texture strip's arrows play their pressed scripts' sound (1072 and 1075 cue tWAV 1030), not the strip button's.
- Checked and kept: the cels' `REGS` hot spots. Against each script's own rectangle, the cel union with the hot spots subtracted fits
  better in 1,356 scripts of Easel, Tp, Picker and Anims and worse in 38.
- Ops 9 and 0xf (a callback to the sprite's owner, a stored word) occur in no script of the original's archives, so there is nothing of
  theirs to play. Op 0xb (hold the end until the sprite's sounds are done) is only in EaselHelp 20001 and 20002, which the shell does not play.

## Looping, and the slide show's dome and undo guy, as the engine sets them up
- A sprite created without flag 0x800000 starts over from its first command at its end; with it, it stops there and its last frame stays
  up (0x100000 clear: once its sounds are done). 0x400000 or 0x200000 start it paused after its first step, so it shows its first frame.
  Console buttons are 0xc08000 (`FUN_00033ba8`).
- A button's hover animation (`FUN_00072084`) takes the record's word 11 as its loop: 0 creates the sprite with 0x800031 (once), else it
  loops (`FUN_00072c66`). The Paint Zone console's 25 hovers all loop (MBTN 75), the trays' all play once (Tp.MHK), the slide show
  console's are mixed (MBTN 888: 18 loop, 8 once). The shell had held every hover on its last frame. The firehose's looping hover cues tWAV
  1029, 0.6 seconds, the length of its six frames. The pointer leaving ends the hover at once (`FUN_000724f6`) unless word 12 is set
  (the firehose 294, the slide show's 1364 and 1381 to 1392; what those do is not read, and the shell ends those too).
- The slide show's dome (`FUN_0007e2f6`, `FUN_0007bc12`, `FUN_00077a78`): the girl (5248), the boy (5257) and the dog (5244) are sprites
  created 0x4c08000, so they stand on their first frame. Hot spots over them send 0x5b3, 0x5b4 and 0x5b2 when the pointer comes over them
  (the pointer tracker `FUN_00074788` starts them), and the 'TOut' timer, every 3 to 7 seconds, picks one of the three; either way the girl
  plays 5248 once, the boy 5257, the dog 5245 or 5246. The shell had looped both kids without a break, mixing in 5249 to 5264, which no
  code found plays, and had the dog stand in for the undo guy.
- The slide show's undo guy is PickerUndo.MHK's sprite 5300 at (3, 256) (`FUN_00077a78`, flags 0xc00600): Undo (302), Redo (303) and
  message 260 play one of 5301 to 5320 at random (`FUN_00018659(0x14b5, 0x14c8)`), each with its own sound (argument + 5300). A sound op
  before a script's first frame end now plays with its first frame (5304, 5305, 5312 and 5315 cue theirs there; it had been skipped).
- One sound plays once at a time: the engine's player has 16 slots and a tWAV already in one is stopped and started over in it
  (`FUN_00159c76`, `FUN_00159059`). The console's hover and turn voices and the movie tools' voices now do the same; the slide show's
  looping hover 5004 (0.7 seconds) cues a 1.0 second sound, which had piled up copies of itself.
- The dome's hot spots are each figure's first frame (the sprite's rectangle after its first step, which `FUN_00073f94` takes), not the
  union of all its frames.
- A frame of an undo guy's move that places no cels (it only cues a sound or waits: script 1095's frames 15 and 25, and others) keeps his last
  picture; drawn empty, the guy had vanished from his pod for that frame. Both guys (Easel.MHK 1095 to 1115, PickerUndo.MHK 5301 to 5320).
- The window is drawn whole again when it comes back (from another Space or app, after a display or scale change, out of full screen or the
  Dock) and when the stage shows or puts away an overlay (`KPRedrawTree`). A slide show console that came back black, with only its dog,
  children and help button drawn on it (the parts that ask to be drawn as they animate), was reported; what emptied it was not reproduced.
- Not done: the engine's slide show also plays the undo guy on message 260, which no console button sends (likely the Edit menu's Undo, not confirmed), and the
  shell's Edit > Undo does not play him; the Paint Zone's guy's own code was not found.

## The stamp's sound, the dome's layering and the slide show's trash
- The stamp tool is `RStampSimpleBitmap` (vtable 0x354928). Its slot 25 (`FUN_00138b72`) loads the section through the base
  (`FUN_0013b416`, which always answers 0x378), then disposes of the start sound and puts tWAV 7320 (0.19 seconds) in its place. So a
  stamp thumps with 7320, never `[SimpleBitmapSnd]`'s 7200 (3.8 seconds), which the shell had played. `RCyclic` (Paint Shapes) and
  `RAlignedStamp` keep the base loader; Paint Shapes now takes `[CyclicBitmapSnd]`, which has no sounds. `canvas_test` checks both.
- The kids' layering in the dome came from the "other moves" (5249 to 5264): they stand at (765, 355), not at the kids' (773, 391) and
  (867, 391), and no engine code plays them. Since the dome runs as the engine has it, only 5248 and 5257 play there, and each easel stays
  in front of its kid through the whole move (checked on a console shot mid-move).
- The trash's pressed script (Picker 5006) has its own rectangle, 19 pixels above the rest script's (5005), and the sprite stands there:
  the pressed art had been drawn from the rest rectangle, 19 pixels too low, its pipe showing as a dark band. A button's pressed art
  is now placed by how far its script's rectangle lies from the rest script's (as the hover art was); only the trash and Tp.MHK 18186
  (one pixel) differ. A press on the trash with no slide chosen no longer beeps: the engine's 1363 (`FUN_0002c61e`) beeps nowhere.

## The name plate, the slide show's placement, press animations and overlapping sounds
- The title plate at the top of the Paint Zone and the slide show console is part of the background picture (Easel tBMP 1000,
  Picker 5000). Its sprite (Easel 1137, cel 260; Picker 5225, cel 126) is a fully transparent cel over it: the engine creates it paused
  (`FUN_0005488a`, flags 0x4c00600) at every console start (`FUN_000595e6`), and its draw callback (`FUN_00054a88` → `FUN_00054912`)
  writes the document's file name in Lucida Grande 15 only when the document has a file (`+0x10 != -1`). So an empty plate before
  a project is saved is the original's look, and the shell keeps it.
- The slide show console came back larger and up to the left on its second showing: the overlay took its own frame, already scaled,
  as its native size. It now takes its bounds.
- A still button with a long pressed script plays it through once on a press, as a console sprite created 0xc08000 does (play once,
  its last frame staying up): the slide show's trash (5006, 11 frames: the can tips and its lid lifts, cels 98 to 103 and back), its New
  can (5026, 9) and the Paint Zone's Flipbook (1127, 5). The shell had shown only the first frame while the button was held, so a click
  blinked the lifted lid.
- Console press sounds, the undo guy's, the firehose's and the console's archive sounds each take a player of their own, as do a tool's
  one-shot sounds (start, stop, direction, effect); only the same sound again starts over. They had shared one player each, so every new
  sound cut off the last one (a press's sound stopped by the undo guy's line, a stroke's start sound by its stop sound).

## The held stamp's thump, the Realistic Paint pictures in the colour, the Madonna's pyramid
- While the stamp is held, its slot 12 (`FUN_00138122`) stamps again every 100 ms (`FUN_0023e2ac` ticks) through slot 9 and slot 19
  (`FUN_0013834a`), and each stamp starts the 7320 thump at +0xa4 when it is not sounding (its playing flag, +0xc, clear). So held down,
  the thump repeats until the release. `KPToolSound` replays the stamp's start sound on a 100 ms timer whenever the last one is over
  (Paint Shapes, RCyclic, stays silent); `canvas_test` holds the stamp and counts the thumps.
- The Realistic Paint row's pictures (Icons.MHK 3500 to 3519, the pads' coverage in greys) are drawn as their paint in the picker's colour
  over the white paper, and drawn again when the colour changes (the row's page kept). They had been dark grey whatever the colour.
- The Madonna (RMadonna) is a drag tool: its press keeps the picture (`FUN_0012088c` → `FUN_00120452`) and each move (`FUN_00132d0c`)
  first copies the last drawn rectangle back from it (`FUN_00120482`), then fills all four sides' triangles with the pointer as their
  apex, in the order of the byte table at 0x2946a0 (0, 1, 3, 2) xor the side the pointer faces. So a pyramid seen from above follows the
  pointer and the last one stays at the release. The shell had laid only the facing side's triangle into the page at each move, so the
  pyramid smeared into a splatter as it was positioned.
- `KP3D_CONSOLEPRESS`'s `Crrggbb` sets the drawing colour (as the picker does).

## Spot check of the press animations, the sound players and the Madonna
- A drag event that did not move is dropped before it reaches `strokeFrom:` (`mouseDragged:`). A zero-length stroke is how the tools tell
  a press, so such an event (a tablet's, or the first after a press) had started the Madonna over at the pointer with new colours and the
  last pyramid burnt in, and would restart Dot to Dot's numbering, plant another Tree, place the Text or ABC again, restart the Particle
  fountain or move the Logs', Bricks' and Mirror's origin. `canvas_test` drags the Madonna through a still event.
- Checked, nothing wrong: only the trash (1363), New (1365) and the Flipbook (301) take the press animation, and the trash's stays inside
  its own rectangle frame by frame (no flash over the console); the slide show console keeps its size and place when shown again; the
  click test passes (0 problems).

## The mixers' butterflies
- The Mixer tray's rows show each effect over a butterfly, as the original's do: every mixer tool's constructor names its picture in
  Icons.MHK (the brushes `FUN_00129368` / `FUN_000183ca`: SmearBrush 0x57 → 3800 to MosaicBrush 0x62 → 3811; the whole picture's
  `FUN_0001832e`, `FUN_0001ac5c`, `FUN_0001b2f6`: XRay 0x41 → 3900 to Mosaic 0x56 → 3921). The shell had shrunk the page into each cell
  and mixed it. Darken and Flip V, which have no engine tool of their own, run over the plain butterfly (3922 and 3923 belong to no tool).
- The Mixer Wand row is the engine's 12 brushes 87 to 98 in order (Smear, Blur, Greyscale, Colorize, X-ray, Emboss, Edge, Nuclear,
  Solarize, Hue Shift, Posterize, Mosaic), each with its butterfly 3800 on; the shell's own 17 (with Sepia, Lighten, Darken, Strip Color
  and Pointilize, which the original has only as Mega Mixer effects or not at all) are gone.
- The Blur and Smear brushes' pads (1001 to 1003) are enlarged to the page's pixels as the real brushes' are; they had stayed at the
  original's size, half as wide on this page. The smear keeps its carried paint from one mouse event to the next of a drag. The tray's
  large size (32) takes the large pad (`KPPadSizeIndex`), as it takes the large step of `KPSizeScaled`; it had taken the middle one.
- Tool sounds: the paint brush (RealBrush) plays [RealBrushSnd]; it had none. The Mega Mixer's colour effects play the whole-picture
  tools' sections (XRaySnd, NuclearSnd, ... and MosaicSnd for the 22nd, the shell's Kaleido) and the wand's brushes theirs (XRayBrushSnd
  ...); both had played the brushes'. The polygon cut plays [ModifierCutPolySnd].

## Movies on the page, stickers dragged onto it
- A movie from the Sounds & Movies tray's MOVIES libraries or Import movie file goes on the page (`KPCanvasView addMovieObjectWithAsset:`,
  `KPPageMovieView`): at the page's middle, as large as its picture up to half the page each way (a later one a little lower and to the
  right), playing. A drag moves it (at least a quarter of it stays on the page), a click plays it again, Option-click takes it off; a new
  page, an opened picture or a slide set into the page takes them all off. It had played in a movie window of its own. The library
  movies' temporary files are no longer removed when the next one is picked (a movie on the page may still be playing it). Not yet: the
  movies are not saved with the document, not in the flattened picture, and not shown by Play; Make video background still beeps.
- A sticker (or a stamp) dragged off the option row follows the pointer at its size on the page and is stamped where it is let go over
  the page, as a click of the stamp tool would (`KPEaselView optionDragHandler`, `dragTrayItem:to:dropped:`); let go off the page it
  leaves nothing. A sticker's stamp is laid at its own size (`setStampImage:natural:`; the SWF drawn at twice its size, as the page's
  pixels are) instead of the stamp's brushSize * 3 wide, and a drag's trail of it is spaced a sticker apart.
- `KP3D_CONSOLEPRESS` gains `Kn` (a drag across the page n percent up) and `Gn` (option picture n dragged onto the page's middle), and the
  shot logs the movies on the page.

## Drippy's drips, the wacky tools at the page's scale, stickers dropped rather than stamped
- Drippy drips (RDrippy): its press (`FUN_00120cfe`) picks the drip scripts of Icons.MHK by size (3200, 8 of them; 3208 or 3224, 16), and
  at pointer events at least 100 to 150 ms apart (slot 12, `FUN_00120c22`) it starts a random one (`FUN_00120adc`) as a sprite at the
  pointer in the current colour, whose callbacks (`FUN_001209a4`, `FUN_00120a68`) lay every frame into the picture: a drop hangs from the
  stroke and runs down. The shell lays each 100 ms frame into the page (`dripAt:`, `stepDrips`, `layDrip:`; the art's cyan takes the
  colour with its shading, the pure green key is left out). It had been only the real brush with the Drippy pads.
- The engine's pixels are the page's points; the shell's page has twice as many pixels. The Spiral's radius and pen, the Whispy circle's
  rings and bands and the Madonna's square (+0x3a, the size table's 5, 10, 20) are now scaled to the page, where they had come out half
  size (the Madonna's base had been the brush size in pixels, a thin wedge). The Spiral steps eight times a 60 Hz tick (the engine steps it
  on every call of its hold loop); at one step a tick it grew a few points a second and showed as almost nothing.
- A sticker picked in the Stickers tray no longer makes the page a stamp: it is held, and dragged off the row onto the page it floats
  there at its own size (`floatSticker:centredAt:`), to be dragged into place with any tool; a press beside it sets it down into the
  picture and paints nothing. Stamps of the Stamp tray still stamp where they are dropped.
- `KP3D_CONSOLEPRESS` gains `Ln`, a one-second drag across the page n percent up (it runs after the other commands).

## Checked against a recording of the original (10.6.8)
- Crayon (RCrayon, slot 19 `FUN_00122ec2`): a stamp of its own, each pad pixel painted only when a random 0...3 is 0, by c / 254, or
  (t + 96) / 508 on a paper texture: the grain. Marker (RMarker, blend slot 66 `FUN_001279f0`): the plain factor, but a channel never
  gets lighter (min of picture and mix), so ink over ink darkens; its press (slot 6) makes the spacing 1.5 times. `KPRealBrushSettings.style`.
- The real brushes' pads (Brushes.MHK), spacing, oscillation, shadow and glint offsets are the original page's pixels: they are enlarged
  to this page's scale (twice), or every real brush (chalk, crayon, marker, the paint brushes, the airbrush, the voice brushes) drew at half size.
- A new page is named "KidPix" (PaintMode.DefaultPageName) with the first number no picture of the Pictures folder has and none given
  out this run (`FUN_001442d2`), on the plate and as the save panel's name; the app starts on the middle size, as the original does.
- The Wacky Paint row is the engine's tools 20 to 44 with 23 Poly in it (Madona, Drippy, Spiral, Poly, TriSpin, ...): without Poly every
  picture after Spiral was one place early. Poly is a Paint tray tool, not the Draw tray's.
- ABC writes General.DefaultABCString ("Kid Pix is fun!") in Jester (the original's Fonts folder), at 3 times the brush size: the
  recording's middle-size letters (a K 2.6 per cent of the page wide). Splat's size field is the size index
  plus one (radii 6 to 16 at the middle size); Tree, Bricks, Log and TriSpin draw at the page's scale.
- The spray can's Paint Shapes and Moving Paints rows show each set's own picture (tBMP 24000 + 100 k beside its cels), not its largest cel.
- The Fill bucket's one-colour patterns (tBMP 20500 on) are shown and laid in the picker's colour (white takes the colour); a click with a
  pattern floods the region under it (the page, or one band of a gradient), the tile at the page's scale; a drag still lays a box.
- The Mega Mixer row is the engine's whole-picture tools 65 to 86 in order (X-ray, Nuclear, Emboss, Lighten, Sepia, Colorize, ColorCycle,
  Strip Color, Pointilize, Posterize, Solarize, then the warps, 86 drawn by the shell's Kaleido) with their pictures tBMP 3900 on; its colour
  effects recolour the whole picture on a click (`wholePicture`), the white paper too. `KPSizeScaled` follows the engine's size table
  (half, one, two times at the tray's small, middle and large sizes).
- The warps ran twice a click (the press, and the release of a click tool): they now run at the press only, once, as the original's.
  Pinch is the original's mapping (a point reads from sqrt(r R), R half the larger side).
- A short page of an option row shows only its own cells' frames, the rest bare panel (the strip art is clipped after the last picture).
- The stamp libraries are read from Contents/Libraries/Stamps and the localized Resources/en.lproj/Libraries/Stamps together (`KPLibraryFolders`):
  the Stamp tray opens on Ad Lib, as the original's does.
- The text tool's box is framed as the original's (dashed outline, blue bar, a handle off each corner), a new box runs across the page, and
  the text starts in Chalkboard 48 read by Alex (Albert where Alex is not installed).
- Stamp Editor (StampEd, `FUN_0008aad6`): the eraser (19003) wipes the whole stamp white, it is not a tool; the picture has no grid; the
  colour starts pale yellow, shown plain in the bar over the palette. A dialog no longer dims the console behind it (the original leaves it bright).
- Backgrounds tray: its BACKGROUNDS, PROJECTS and MAPS tabs list en.lproj/BGCategories.plist's colorBackgroundsNames, blackAndWhiteOutlines
  and countries (with their localized names, "3D Scenes"), and a library's items come in Backgrounds.plist's order (Castle, Desert,
  Dungeon...). A project or a map is laid as the background. The twelve en.lproj background libraries (the eleven map sets and
  Alphabet) were the Windows set; they are now the Mac installer's (KIDPIX3D.dmg, Setup/Libraries), whose Africa.klb has the hash the
  original's CodeResources seals, and the maps are the recording's green ones.
- A floating sticker has the original's buttons round its dashed box (the user guide's): a resize handle off each corner (the opposite
  corner stays; free per side, Shift keeps the proportions), Path Animation and Loop Path above, flip top to bottom and left to right
  below. The arrow keys move it (Control ten at a time) and Delete removes it (in path mode only its path). Path Animation: a drag records
  the sticker's path and Play moves it along it (Loop Path: round a closed path, back and forth along an open one). Stickers stay objects
  over the picture when they are let go (`stickerObjects`): the grab hand lifts one again, a cut or a background bakes them in, and
  saving, undo and Flatten take them. The flags' libraries keep their names ("Flags - Africa").
- Cut tray: the row of CutRgns.MHK tBMP 13000 to 13013 (free hand, polygon, oval, box, then the ten shapes) chooses the cut and its shape;
  the polygon cell cuts by corners (a press for each, a press on the first closes it).
- Big Eraser: its row is the engine's screen transitions (tools 124 to 137: Clock Face, Iris Heart, Iris Star, Windmill, Page Tear,
  Square Spiral, Implode, Engulf, Fade, Explode, Kaleidoscope, Waterfall, Wipe Right, Vanish), pictures Icons.MHK tBMP 3701 on; with one
  chosen a click empties the page by that transition.
- The Play triangle shows its greyed art (the console record's s[3], script 1042) and takes no press while the page has only paint.
- Help ("?"): resting on a button shows the original's yellow splat (EaselHelp.MHK tBMH 20000 cels 13 to 17, the smallest that holds
  the words) with its HelpStrings.N (Localizable.strings, by ExtendedHelp.plist's id) in Jester 16 beside the button, over the page,
  as well as speaking it; it goes when the pointer leaves the button or Help is turned off.
- The Backgrounds tray's chosen tab (BACKGROUNDS, PROJECTS or MAPS) stands up in the tray's colour (its s[3] art), the others dark.
- The option row's number is the original's glowing blue seven-segment digits (Easel.MHK tBMH 1000 cels 74 to 83), not a system font,
  and the Flipbook counter ("3 of 3") is Lucida Grande Bold (10.6's bold system font) in the recording's dark blue.

## The paint brush, from the recording
- The Paint tray's brush (the Realistic row's first, the glob) is RRealBrush with [RealBrush]: pad 1004, a dry-out of 100 down to 64 and a
  smear bias of 2; the shell had drawn it as a plain semi-transparent line, beaded where the segments overlapped. Its stamp
  (`FUN_00127f16`) lays the brush's load instead of the colour, and where the picture under a pad pixel is not white paper the load takes
  up smearBias per cent of what that pixel became (`KPRealBrushSetCarry`): over its own soft edges the brush muddies and runs pale and
  streaky along the stroke, as the recording's loop does. The load is filled with the colour at each press.
- The Realistic row is the engine's tools 0 to 3 in order (RealBrush, Airbrush, BristleBrush, ExtrusionBrush), then the 16 custom brushes,
  as the recording's row shows (glob, airbrush, bristle, extrusion, star); the Airbrush had been left to the spray can alone. Picked here
  it keeps the brush's trays and this row up.

## The mixer sounds, read from the code
- A Mega Mixer effect is `RWackyEffect` (vtable 0x347348): its slot 25 (`FUN_0001ae54`) reads `startSoundID` of `[<tool name>Snd]`
  (XRaySnd 7411, NuclearSnd 7398, EmbossSnd 7391, ...) and slot 22 (`FUN_0001adf6`) plays it at the press, stopping it first if it is
  still playing; slots 23 and 24 do nothing (no loop, no stop sound). The port plays the same.
- A Mixer Wand brush is `RWackyEffectBrush` on the base tool's sound slots 22 to 25: start 7255, loop 7256 while it moves, the direction
  sounds the section names and, for Emboss to Mosaic, stop 7317. The Smear wand has its own (7295 to 7298, no loop).
- KPD3.cfg has `[BlurBrushSnd]` twice. The original's reader (`FUN_0021ecbe` / `FUN_0021ee15` / `FUN_0021ed61`) takes the first section of a
  name and stops at the next `[`, so the first one counts (north 7251, south 7252, east 7253, west 7254); `KPConfig`'s first match gives
  the same values.
- Matching the recording's audio could not confirm these: the Mega Mixer clicks match no archive sound well (7411 at most 0.17), and the
  Tp.MHK sounds that come out on top (18032 is the Mega Mixer button's pressed script 18091, the mixer turning over) explain under a fifth
  of the energy. The recording shows the button not turning over while an effect runs.

## Mixer cursors, the Mix well, the login's buttons, tray tools turning in
- The Mixer Wand's effects take the stick blender cursor (tCUR 10011), the Mega Mixer's the hand mixer (10010); seven effects are in both rows,
  so the mixer in use (the canvas's wholePicture) decides (`cursorNameForTool:`). All had taken 10010.
- The Mix tool well (237) brings up the Mega Mixer with its last effect (X-ray at the start), as the recording's Mix tray opens; it had picked
  the Smear wand.
- The login at start-up is RDlgLogin's first table (MBTN 777): Go (1500, and Return) logs in with the chosen name or the typed one (which joins
  the list) and Quit; its Cancel (1395) shows only for File > Login… once the console is up. The second table (778: Done, Add, Delete, Quit)
  is not the start-up screen; the recording shows Go and Quit only.
- Every tool of a tray whose rest script is an animation turns into place as the tray comes up, with that script's sound (the spray can,
  the fill buckets, the erasers, the mixers: e.g. the Mega Mixer 18090 with 18031, the Wand 18093 with 18034), as the brushes did; the
  recording shows the mixers turning in over the first second. So a press on a tool well on the left sounds twice: its own click, then the
  new tray's tools. Not done: the original draws the tools' shadows as light recessed wells in the tray; the port's are plain dark shadows.

## The trays' moulded wells, the opening's ending
- Each tool tray sits on its own moulded backdrop in Tp.MHK (one-frame scripts over the whole tray, `KPTrayBackdrop`), with wells shaped to
  its tools, found by laying each tray's tools on each backdrop: Draw 18044 (already used), Paint 18045, Fill 18046, Mix 18047, Eraser 18051,
  and the Grab tray (glove and scissors) 18050, which had been given Paint's 18045. The Stamp tray's field has no wells and stays plain. The
  wells are the light hollows with a dark rim the recording shows around the tools; the tools' own shadows are 20% black in their cels.
- The opening (KPSplash): the recording shows the theatre and the firefly, then at 50 s the whole scene shrinking away (11008) with the
  saucer leaving (11009) at 51 s, then the fireworks (11012) over the bare sky from 52 s to the login. The chain had the fireworks over the
  theatre before the scene went; it is now 11011, then 11008 + 11009, then 11012, the shrunken scene gone when the fireworks start.
- `KP3D_FRAMES=dir` (`KP3D_FRAMES_SECS`, 60): the app's visible windows saved every half second, then quit, for comparing animations with a
  recording (only the app's own windows).

## The wacky pens as the engine times them, shapes that show while dragged, the firehose, a dragged 3D toon
Twelve Wacky Paint tools drew wrongly or showed nothing until the release. Read again from the vtables (slot 9 the moved point, slot 12 the
point handler, slot 19 the stamp):
- **Loops, Loops 2** (`RLoopingLine`): slot 9 is the base's (`FUN_0013b0f8`), one stamp for each moved point, at the pointer. The shell
  stamped once a pixel of travel, so the angle went round every 16 pixels and the loops came out as a fine scribble; now one stamp a
  move, the loops as wide as the pointer is fast. The press lays nothing.
- **Leaky pen** (`RLeakyPen`): a timed pen (slot 12 `FUN_0013aefe`: the stamp every `this + 0xf0` ms while the button is down, 40 here).
  The press and every moved point (slot 9, `FUN_001322a2`) put the radius back to the pen size (2, 5, 10: slot 0 `FUN_00131e68` halves the
  table), the stamp grows it by 0.5 and fills the blot. A moving pen leaves a row of dots, a resting one a blot that swells. The shell
  grew the radius with the distance to a cap of 40 (the 40 is the interval), a bar of one width.
- **Dot to dot** (`RDotToDot`): timed too, 400 ms (`FUN_0011ff8e`). A moved point raises the ready flag (`FUN_0012040c`), the stamp lays a
  dot only when it is up. The shell laid one every 10 pixels. The line through the dots (`FUN_00141d58`) shows while the button is down
  and goes at the release (`FUN_0012004a` puts the picture back); the shell draws it over the view. The shell's first dot is at the
  press (the engine's 400 ms into it), so a click leaves a dot.
- **Poly** (`RPoly`): the press is the first corner; a moved point (slot 9, `FUN_00136412`) puts down another when more than 1000 ms have
  gone by since the last; slot 19 (`FUN_001366ee`) puts the picture back as the press found it and draws the corners and the pointer:
  filled even-odd, or a 1 pixel line under three points or with Shift. The release keeps what the last move drew. The shell had recorded
  the whole path and filled it at the release. `polyVertexInterval` is the second (the tests make it negative: every move a corner).
- **Particle** (`RParticle`): the frame (`FUN_00135458`) steps every particle and draws the live ones as GL points in their colour of
  the moment (`FUN_0013518e`); only a landing particle is set into the picture (`FUN_00134ef0`). The shell showed nothing of the flight,
  so the dots came a second after the press; the live particles are now drawn over the view. The emitter runs in the engine's pixels
  and a landed particle is a block of the page's (it had been half a point wide).
- **Window, Door, Door 2, Roof, Rainbow, Color tile**: slot 19 draws the whole shape from the press to the pointer at every moved point,
  over the picture as the press found it (`FUN_00120452` copies it at the press, `FUN_00120482` puts the rectangle back). The shell showed
  an outline (nothing for the Rainbow and the tile) and drew at the release. `takeDragBase` / `restoreDragBase` keep the picture's bytes:
  an image of the context would share the memory the Rainbow and the tile write.
- The pens' sizes are the engine's pixels: the Leaky pen's radius and growth, the loops' radius and 2 pixel line, the dot and its number
  are scaled to the page (`enginePixel`), where they had come out half size.
- `timedToolTick` is the timed stamp (the tests call it); `KP3D_FRAMES_EVERY` sets the seconds between the frames `KP3D_FRAMES` saves.

The firehose: 3X already lays each frame of the jet on the console's canister and hides the console's extinguisher while it plays
(`docs/deluxe3x-edition.md`); the 3D editions now do the same.

A 3D toon dragged from the Animations tray, or moved on the page, crashed in ImageIO (`IIOImageRead::getCFDataBytesAtOffset`, a bad
address): `MHK3DACreateImage` made its image over the toon's own PNG bytes without copying them, the image decodes when it is first
drawn, and the canvas frees each toon as soon as it has the frame's image. The image now owns a copy of the bytes.

## The firehose sprays at the press; movies on the page show, play and move
- **Firehose delay.** Each press decoded the eleven jet frames of `Eraser.MHK` script 3900 and fitted every one onto the console's canister
  before the first frame went up: 1.1 s, nearly all of it the fit (`CanisterPlace` compared every pixel of the canister at each of the
  49 x 49 offsets). The fit now runs over the canister's red pixels only, which finds the same offsets (0.1 s); the frames and their
  places are made once (`loadJet`, 1.5 s after the console opens, while it sits idle) and kept, so a press only plays them. The first
  frame goes up with the press: it had waited one frame's time with the console's extinguisher already hidden. `KP3D_VERBOSE` reports
  how long the jet took to make.
- **Movies on the page.** A movie from the Sounds & Movies tray (or Import movie file) went on the page as an `AVPlayerLayer` and played,
  but nothing showed: the console in full screen is the 1024 x 768 stage scaled through its bounds, and Play picture hides the console
  and draws the page in its own view from the flattened picture, which has no movies. `KPPageMovieView` now draws its frames itself,
  taken from an `AVPlayerItemVideoOutput` as they come due (60 times a second while it is in a window), black until the first one. Play
  picture draws them over the page where they sit (`drawMovieObjectsInPageRect:`, the page redrawn 12 times a second and the movies 36)
  and starts them from the beginning (`restartMovieObjects`). A drag through the window moves a movie about the page, a click plays it
  again, Option-click takes it off.
- Test hooks: `KP3D_CONSOLEPRESS` `Wx1:y1:x2:y2` is the `D` drag sent through the window, to whatever view is under the pointer (a movie);
  the console shot's `page movie` line gives the size of the frame each movie shows. canvas_test writes a red H.264 movie and checks
  that its view, Play picture's drawing and a restart all show or play it.
