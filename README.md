> **Remastered preview: 1.12.0-beta.3.** Adds an option to hide the two HUD mouse shortcuts. Optional MSAA, selective world filtering and centered Beenox panels are also available. See [preview settings](docs/remastered.md). The preview uses the same gameplay agreement and Legends Classic content as stable 1.11.2, so those versions can play online together. The stable line is below.

> **Prepared stable update: XML2 Fix 1.11.1**, paired with Legends Classic 0.6.1. Update Fix first, then LC and Rebuild. Skirmish is experimental; separate-PC acceptance is required before publication. Back up saves.

<p align="center">
  <img src="docs/images/banner.png" alt="XML2 Fix — Xbox controllers & online play for X-Men Legends II (PC)" width="100%">
</p>

<p align="center">
  <a href="https://github.com/ChronoRixun/xml2-fix/releases/latest"><img src="https://img.shields.io/github/v/release/ChronoRixun/xml2-fix?label=download&color=ad6bff" alt="Latest release"></a>
  <a href="https://github.com/ChronoRixun/xml2-fix/actions/workflows/build.yml"><img src="https://img.shields.io/github/actions/workflow/status/ChronoRixun/xml2-fix/build.yml?branch=main&label=build" alt="Build status"></a>
  <img src="https://img.shields.io/badge/platform-Windows%20x86-0078d6" alt="Windows x86">
  <a href="LICENSE"><img src="https://img.shields.io/github/license/ChronoRixun/xml2-fix?color=2d5b94" alt="MIT License"></a>
</p>

<p align="center">
  <b>Drop in one file. Pick up your pad and play, alone or on the couch.</b>
</p>

---

**X-Men Legends II: Rise of Apocalypse** on PC detects your controller and then leaves it completely unbound. The PC version only ships keyboard defaults, so the game sends you to *Advanced options* to assign all 42 actions by hand, for every player. And its online mode has been dead since GameSpy shut down in 2014.

**XML2 Fix** takes care of the controls and the display, shows what you're playing on Discord, lets mods live in their own folder, and is working on online play:

|                       | Without the fix | With the fix |
| --------------------- | --------------- | ------------ |
| First start with a pad | "go to Advanced options", nothing bound | console-style layout, ready to play |
| Local co-op           | bind every pad yourself | players 2–4 get pads 2–4 automatically |
| Modern Xbox pads (e.g. over Bluetooth) | odd axes and trigger behaviour | one consistent layout for every pad |
| Button prompts        | keyboard keys everywhere, pad or not ("[E] Talk") | the pad's buttons for a player on a pad, **A B X Y** in their colours ([details](#button-prompts)) |
| Online                | GameSpy servers gone | redirected to [OpenSpy](https://openspy.net), with the right address on PCs with WSL, Hyper-V, Docker or a VPN (lobby: [in progress](#-online)) |
| Display               | exclusive fullscreen only, switches your monitor's mode, no native resolution in the list, 60 fps | borderless or windowed at your desktop's resolution, frame rate and vsync of your choosing, [set in the game's own options](#%EF%B8%8F-display) |
| Discord               | — | shows what you're playing on your profile: the zone, your heroes, online co-op ([details](#-discord), easy to switch off) |
| Mods                  | copied over the game's files, hard to undo | a `mods` folder with a load order; the game's files stay untouched ([details](#-mods)) |
| Big mods              | 40 actors per zone, then a crash | up to 127 when a mod asks for it ([details](#bigger-zones)) |
| Setup                 | — | copy one file |

**Current release: XML2 Fix 1.11.0**, paired with Legends Classic 0.6.0 (content 38 / catalogue 8 / LC48).
Update XML2 Fix first, update the builder, then Rebuild and Play. Beta.1-7 saves load; back up SaveLC.
Every online player needs the matching stable build. See [release notes](packaging/release-notes/v1.11.0.md)
and [remaining limits](docs/KNOWN-ISSUES.md). Iceman and Magma skating follows the first game's rank limit.

Maintainers: [stable and beta release instructions](RELEASING.md).

Online codes, public games, default-on drop-in in the port and solo-story watchers. Four-player start is fixed;
hero swaps survive level changes, with solo hand-back only through the segment and its end (rule 26 revision 6).
Slow-player drops are disabled; LAG warnings may remain. Frozen or disconnected guests are removed by agreement
while survivors continue (rule 25 revision 4). Host drop/freeze ends the joiners' session with "lost connection to
the host"; no host migration. Includes 1.7.1. Online was tested on one PC with two instances of the game; play
between separate PCs and four-player WAN coverage are not certified here.
See [CHANGELOG.md](CHANGELOG.md), [1.8.0 release notes](packaging/release-notes/v1.8.0.md),
and the [player guide](https://github.com/ChronoRixun/legends-classic/blob/main/docs/ONLINE.md).

## ⚡ Install

1. **[Download the latest release](https://github.com/ChronoRixun/xml2-fix/releases/latest)** and unzip it.
2. Copy **`dinput.dll`** into the game folder, the one that contains **`XMen2.exe`**.
3. Start the game. Your controller is already bound.

**Uninstall:** delete `dinput.dll` from the game folder (and `xml2-fix.ini` / `xml2-fix.log` if they are there). Your bindings stay as they are and can be changed or reset in the game's *Options → Controls → Advanced*.

### What's on by default

No settings file is needed. Without one, the fix does the following; everything else in this README stays off until you set it in `xml2-fix.ini`, a plain text file you create next to `dinput.dll` ([every key](#%EF%B8%8F-settings-xml2-fixini)). The [Ultimate Legends launcher](https://github.com/ChronoRixun/ultimate-legends) can edit the same file for you.

| On by default | What it does | To switch it off |
| ------------- | ------------ | ---------------- |
| Pad support and the [layout](#-the-layout) | pads are presented to the game as one it understands; the console layout is added to empty or default bindings | uninstall; rebind in *Advanced options* (your own bindings are never overwritten) |
| [Button prompts](#button-prompts) | a player on a pad sees the pad's buttons in prompts | `[Input]` `Prompts=off` |
| Controller scan cache | lists controllers in the background and discovers XInput slots once a second | `[Input]` `CacheDeviceScan=0` |
| Mouse in cutscenes | while a cutscene plays, the mouse no longer outlines characters or clicks to move (the keyboard and pads were already ignored there) | `[Input]` `CutsceneMouse=0` |
| [Discord Rich Presence](#-discord) | with the Discord app running, your profile shows the zone, your heroes and the mode | `[Discord]` `Enabled=0` |
| [OpenSpy redirect](#-online) | the game's GameSpy lookups go to OpenSpy | `[Online]` `Domain=off` |
| [LocalIP](#-online) | the game takes the address this PC reaches the internet from as its own, not a virtual adapter's | `[Online]` `LocalIP=first` |
| [Four rows in *Advanced options*](#%EF%B8%8F-display) | display mode, frame rate, VSync and run in background; they change nothing until you change them | `[Display]` `InGameOptions=0` |
| Combo popup guard | a team-combo popup that could not get both heroes' heads (the game's model pools full) is hidden instead of crashing the game (XMen2.exe+0x1a6848); the combo still counts | `[Game]` `ComboPopupGuard=0` |
| [Mods folder](#-mods) | files in `mods\` next to the game are used in place of the game's; with no files there, nothing is hooked | remove or empty `mods\`, or switch a mod off in `mods\load-order.txt` |
| `xml2-fix.log` | what the game saw and what the fix did, written next to the DLL at every start | — |

## 🎮 The layout

Raven's console layout, taken from the game's own console button map and put in the same positions on an Xbox pad:

| Pad | Action | | Pad | Action |
| --- | ------ | - | --- | ------ |
| Left stick | Move | | Right stick | Camera |
| **A** | Attack / Power 1 | | **B** | Smash / Power 2 |
| **Y** | Jump / Xtreme | | **X** | Use / Boost |
| **RT** (hold) | Use Powers | | **RB** | Energy Pack |
| **LT** | Call Allies | | **LB** | Health Pack |
| D-pad | Choose hero | | Right stick click | Map |
| **Start** | Pause | | **Back** | Stats |

Hold **RT** with a face button for powers, as on console. In menus, **A** accepts and **B** goes back.

- **Player 1** gets pad 1 *alongside* the keyboard (the pad is the secondary binding), so keyboard play keeps working.
- **Players 2–4** get pads 2–4.
- The fix only fills in bindings that are empty or still on the game's defaults (or on a layout an earlier version of the fix wrote). Anything you've customised is left alone, and you can rebind freely afterwards (one known catch: the on-screen prompts follow the fix's layout, not your custom bindings, [#8](https://github.com/ChronoRixun/xml2-fix/issues/8)).

### Button prompts

The PC version names every prompt after the keyboard, pad or not: *[E] Talk to Jean*, *[P] Assign*, the tutorial hints, the skills screen's power wheel. With the fix, a player on a pad sees the pad's buttons, as on console: **A**, **B**, **X** and **Y** as the letter in its Xbox colour, the rest as *[LB]*, *[Start]*, *[D-pad Up]*. Each player's prompts follow the device they last pressed something on, so switching between keyboard and pad switches them too.

The power wheel also shows the buttons that fire its powers in play: the stock game labels it with the team menu's own keys (*[Esc]* on the right, the menus' back key), not the ones you hold *Power* with in a fight.

```ini
[Input]
Prompts=auto       ; auto (the default): the device each player last used; pad; keyboard; off: the game's own prompts
PromptColors=1     ; 0: every pad button as [A]-style text
```

**Controllers:** tested with an Xbox Wireless Controller (Series X|S) over Bluetooth. Other Xbox One / Series and Xbox 360 pads, and third-party XInput pads, use the same path and are expected to work. PlayStation and Switch pads work through a tool that presents them as an Xbox pad (Steam Input, DS4Windows); untested. Tried one? Please [open an issue](https://github.com/ChronoRixun/xml2-fix/issues) and say how it went.

## 🌐 Online

> **Status:** hosting works on OpenSpy (the game registers and shows in Join Game's list; the PC version has no region step), and host-to-join co-op sessions were tested end to end. A join across two different home networks (NAT traversal) hasn't been tested yet - reports welcome. Details: [docs/online-status.md](docs/online-status.md).

The game finds servers and other players through GameSpy, which no longer exists. [OpenSpy](https://openspy.net) runs community replacements for GameSpy's services, and the fix points the game's lookups there (`xmenlegpc.master.gamespy.com` → `xmenlegpc.master.openspy.net`, and so on).

To use another server (for example one you host yourself) or to switch the redirect off, create `xml2-fix.ini` next to the DLL:

```ini
[Online]
Domain=openspy.net   ; or your server's domain, or: off
```

`Domain=off` is the only way to switch the redirect off: an empty `Domain=` is the default, `openspy.net` (in 1.1 it switched the redirect off). How every value is read, comments included: [Settings](#%EF%B8%8F-settings-xml2-fixini).

**What OpenSpy sees.** OpenSpy is an independent community service, not part of this project. The game talks to it only from its *Play Online* menu on, and sends what it sent to GameSpy: your public IP address (as with any server), the game's name and version, and, when you host, the hosted game's details and this PC's local address in its heartbeats. Players in a game together connect to each other directly, so they see each other's addresses, as in any peer-to-peer game. The fix itself sends nothing to OpenSpy or anywhere else; it only changes where the game's lookups go.

**A server of your own without DNS names** (a self-hosted OpenSpy, for example [its Docker setup](https://github.com/openspy/compose) on your own PC or LAN): give its IPv4 address instead, and every GameSpy (and OpenSpy) host name the game looks up resolves to it.

```ini
[Online]
Server=127.0.0.1     ; every *.gamespy.com / *.openspy.net lookup -> this address; wins over Domain
```

The game looks up `xmenlegpc.available` and `xmenlegpc.master` (UDP 27900: the availability check and a hosted game's heartbeats), `xmenlegpc.ms<N>` (TCP 28910: the game and region lists) and `natneg1`/`natneg2` (UDP 27901), all under `gamespy.com`, so that server needs those ports. `xml2-fix.log` lists each name the first time it is sent there (`online: xmenlegpc.master.gamespy.com -> 127.0.0.1 ([Online] Server)`). A value that isn't an IPv4 address is ignored, with a line in the log, and `Domain` applies.

**The game's own address (LocalIP).** The Play Online screen shows a *LocalIP*: the address the game binds its game socket to (UDP 5165) and lists first in a hosted game's heartbeats. The game takes the first address Windows gives for the PC's own name, and Windows lists them in adapter order, not by route - so on a PC with WSL, Hyper-V, Docker or a VPN, it is often a virtual adapter's (`172.18.x.x`, say) that can't reach the internet, and hosting online fails. The fix puts the address Windows reaches the internet from (the default route's) first instead; the others follow in Windows' order, so LAN players still see them all.

```ini
[Online]
LocalIP=auto         ; the default. Or: first (Windows' order, as without the fix), or this PC's LAN IPv4 address
```

An address that isn't this PC's is ignored and `auto` applies. Without a route to the internet, Windows' order stays. `xml2-fix.log` shows the list once, before and after (`online: this PC's addresses (<PC_NAME>): <VIRTUAL_IP>, <LAN_IP>` then `online: LocalIP: <LAN_IP> first (...): <LAN_IP>, <VIRTUAL_IP>`; placeholders stand for the adapter addresses).

**A mod that is another game** (the X-Men Legends I port) uses the same GameSpy name as XML2, `xmenlegpc`, so without a version of its own its hosted games would show up in XML2's lists and the other way round, and a join would load the host's zones on the other game's install. The game tells GameSpy and other players its version, `1.30`, and finds no games of another version (in the server list, on the LAN or by *Connect by IP*); `GameVersion` gives it another (since 1.6.0 the version also reaches the answer a host gives to LAN searches and *Connect by IP*, so two builds with the same `GameVersion` list and admit each other that way too):

```ini
[Online]
GameVersion=X1.0     ; 1 to 4 letters, digits, '.', '-' or '_'; leave out for the game's own 1.30
```

It is written into the game's version string before the game starts (it copies it at start-up), after the bytes are checked against the retail build; `xml2-fix.log` says so (`online: GameSpy game version X1.0 ...`). Players on different versions don't see or join each other's games.

**Co-op between port builds: the gameplay agreement.** A mod that changes how the game plays (the X-Men Legends I
port: its save format, its entity capacity, its Master Mold, the way its explosions hit) can only play online with a
partner whose game does exactly the same, or the two games drift apart. From 1.4, when a player joins, both games
exchange a record of the gameplay rules each one actually installed - not what its ini asked for - and the entity
layout it runs with; a mismatch, or a rule that failed to install on either side, refuses the join before anything is
loaded. The joining player gets the game's own dialog (*Incompatible gameplay or an unverified installation...*); the
host keeps its session and sees the reason in the lobby (in place of the advice text, for a minute) or as a short line
in play: different gameplay settings, the fix not loaded on one PC, or another build. XML2 as it ships, without any of
these keys, plays online exactly as before. From 1.5 the record is a fixed 108-byte digest whatever the number of
rules, and a refusal names the setting that differs on both PCs. Protocol revision 4 keeps that framing and
requires [fresh-tail campaign transfer](docs/native-fresh-tail.md); protocol 3 and older peers are refused as another
build before native admission. The record and its rules: [docs/gameplay-agreement.md](docs/gameplay-agreement.md).

With raised entity capacity, [saved-campaign receive backpressure](docs/online-campaign-transfer.md) prevents a full
native message pool from acknowledging campaign data it could not store. All four shared pools are checked;
outgoing replies/fragments are preflighted, and a pressure stall ends safely after 30 seconds without sequence
progress. The stock send rate remains unchanged:
a transfer that is still advancing can take several minutes. Save formats and agreement records are unchanged.

**Diagnosing online problems:** add this to `xml2-fix.ini` and `xml2-fix.log` will list every connection and query the game makes:

```ini
[Debug]
LogNetwork=1
```

## 🖥️ Display

Out of the box the game runs in exclusive fullscreen, switches your monitor to the resolution in its settings (1920x1080, say, on a 2560x1440 screen), doesn't offer your screen's own resolution in *Options → Video* and caps itself at 60 fps.

**In the game:** *Options → Controls → Advanced* gets four rows under *FSAA*: **Display mode** (Fullscreen / Borderless / Windowed), **Frame rate** (30 to 240, your desktop's refresh rate, Refresh, Unlimited), **VSync** (Off / On) and **Run in background** (Off / On). Left/right, Enter or a click cycle a value. The active controller's Accept and Back buttons work like Enter and Esc. *Accept* keeps it, *Back* or Esc asks before discarding, *Revert to default* puts the rows back to the stock values. A row set to its stock value (Fullscreen, 60, VSync Off, Run in background On) removes its key from `xml2-fix.ini` on *Accept*, so the game is back to its own behaviour (its own fullscreen, its own 60 fps cap) rather than the fix's version of that value. Frame rate, Run in background and, in a window, VSync take effect at once; the display mode (and VSync in fullscreen) after a restart, and the panel says so. Nothing changes until you change a row: with the rows untouched and no `[Display]` keys the game runs exactly as before, rows aside (its Video options list included - see *Resolutions*).

The rows read and write `xml2-fix.ini` next to the DLL, the same keys you can set by hand (a launcher can edit them too):

```ini
[Display]
Mode=borderless      ; fullscreen, borderless or windowed; leave out for the game's own behaviour
Width=0              ; force a resolution; 0 = your desktop's size (borderless) or the game's own setting
Height=0
Topmost=0            ; borderless/windowed: 1 keeps the game above other windows
RunInBackground=1    ; borderless/windowed: 0 pauses the game when another window has the focus, like the stock game
FrameRate=refresh    ; a number of fps, refresh (your desktop's rate) or 0 (unlimited); leave out for the game's own 60 fps cap
VSync=0              ; 1 or 0; leave out for the engine's own setting
HideHudMouseButtons=0 ; 1 hides the PDA and X-Men mouse shortcuts after a restart
InGameOptions=1      ; 0 hides the rows in Advanced Options
ResolutionList=all   ; all: up to 64 entries in Options → Video, in every mode; game: the game's own 20; leave out for the game's own list
```

**HUD mouse buttons.** Set `HideHudMouseButtons=1` to hide the PDA and X-Men buttons at the top of the
screen and disable their mouse shortcuts in X-Men Legends II and Legends Classic. Esc/F1 or Start/Back
still open those menus. Restart the game after changing the setting. Omit the key or set it to `0` to
show the buttons. This option works with Remastered on or off and each online player can choose it independently.

- **borderless**: a window without borders covering the screen, at your desktop's resolution and refresh rate. Your monitor's mode never changes, alt-tab is instant and the game keeps running behind other windows.
- **windowed**: a normal, centred window with a caption, the size of the resolution the game is set to (or `Width` x `Height`).
- **fullscreen**: the game's own exclusive fullscreen, but the desktop resolution is offered in *Options → Video*, and at that resolution the desktop's refresh rate is kept.

**The mouse in a window.** The game maps a mouse point to its menus against its own resolution, while the picture is
stretched over the window. When the window is not that size - Windows shrank it after it moved to a monitor with
another scaling (1280x720 dragged from a 125 % monitor to a 100 % one became 1023x575), or it was resized - the hover
sat ever further below the cursor and the last rows of a menu (the main menu's Quit, in-game menus alike) could not be
reached. From 1.4 the game gets the point it is actually shown at, and a windowed game keeps its size when it changes
monitors (a maximized or minimized window is left to Windows).

**Exclusive fullscreen on high-refresh desktops.** On some PCs (seen at 2560x1440 and 180 Hz) the game's own
fullscreen device request failed, and the game then reset its resolution settings. From 1.5 the fix asks only for a
mode the adapter lists (a resolution it doesn't list falls back to the desktop's mode and refresh rate), the panel's 8x
FSAA asks for 8 samples and every mode lowers a request to the highest level the adapter supports at the device's real
format, and in the fix's own modes a failed device no longer wipes the display settings. If exclusive fullscreen still
fails on your PC, `Mode=borderless` runs at your desktop's resolution and refresh rate.

**Resolutions.** The game keeps its Video options list in a table with room for 20 entries and no bounds check: a modern adapter offers more sizes than that (24 on the development PC), and the ones past the 20th are written over the default key bindings that follow the table. With a `Mode` set the fix builds the list itself (your adapter's sizes plus your desktop's) and trims it to those 20. `ResolutionList=all` gives the game a table of its own with 64 entries instead (after checking the game's code is the retail build's; on any other build the list is trimmed to 20, so it can't overflow), and fills the list in every mode, the game's own included: every size your adapter offers, your desktop's resolution and, in the borderless and windowed modes, the common sizes of your desktop's aspect ratio plus half and three quarters of it as render-scale presets (1280x720 and 1920x1080 on a 2560x1440 desktop, stretched to the screen in borderless mode). `ResolutionList=game` keeps the game's 20-entry table but trims the list to it in every mode (the overflow fix alone). Without `ResolutionList` and without a `Mode`, the list is the game's own, overflow and all, as it ships. `Width`/`Height` from the ini shows as the selected entry. A resolution still applies at the next start, with the game's own restart notice.

In borderless mode with `Width`/`Height` at 0 the game starts at the desktop size every time; a resolution picked in the menu applies for that session (it is stretched to the screen). Everything the fix decides about the window, the Direct3D device and the list is written to `xml2-fix.log`.

**Frame rate.** The game caps itself at 60 fps by spinning on a core at the end of every frame, whatever your monitor does. `FrameRate` switches that spin off and paces frames with a high-resolution timer instead: `FrameRate=144` for 144 fps, `FrameRate=refresh` for your desktop's refresh rate, `FrameRate=0` for no cap at all. The game's simulation clock runs on wall-clock time (measured game-clock to wall-clock ratios stay near 1), so a higher frame rate doesn't change its speed. Some effects still update once per frame. **Unlimited** can change motion, such as Phoenix's flight descent, and the timing of per-frame events such as enemy AI decisions. Menus, popups and conversations stay at 60 fps (or at `FrameRate` when that is lower): their animations and key repeat run on time as well, but they take a button press from one frame to the next with no debounce, so at 180 fps a d-pad's bounce or a stick resting near its threshold registers as a second press and the highlight skips items. The fix reads the same state the game's own "is a menu up" test reads and goes back to your `FrameRate` as soon as you are playing; movies and loading screens keep it too. `FrameRate` and `VSync` work in every mode, the game's own included; without them nothing about the frame timing changes.

**VSync.** In `fullscreen` (and the game's own mode) `VSync=1` waits for the vertical blank and `VSync=0` never does (the engine's own default). In `borderless` and `windowed` Direct3D 8 has no usable vsync (the only one it offers runs at about 32 fps on a modern desktop), so there `VSync=1` means frames are paced at your desktop's refresh rate, never above `FrameRate`, and the desktop compositor shows them without tearing; with `FrameRate` left out the game's own 60 fps cap stays in charge.

## 💬 Discord

On by default. With the Discord app running on the same PC, your Discord profile shows what you're doing in the game while it runs, with a picture for the game and a badge for the mode, as it does for newer games:

> **X-Men Legends II**<br>
> Act 1 · Sanctuary<br>
> Wolverine, Storm +2 · Lv 10-12<br>
> 00:42 elapsed

The X-Men Legends I port shows as **X-Men Legends**, XML2 as **X-Men Legends II**. The fix tells them apart by the port's `Scripts\x1` folder (in the game folder, or in a mod that loads: one `mods\load-order.txt` switches off doesn't count) or its `[Game] PostgameScript=x1/...` or `SaveFolder=X-Men Legends`.

| In the game | Discord shows | Badge |
| ----------- | ------------- | ----------------- |
| The main menu, and before the first zone | In the menus | *menu*: In the menus |
| A zone | The act and the zone's name as the save screen has it (*Act 1 · East Manhattan*), then your party: one or two heroes with their levels (*Wolverine Lv 3 · Cyclops Lv 1*), three or four shortened (*Wolverine, Cyclops +2 · Lv 3-5*). Heroes by the names the game shows (*Jean Grey*, not `phoenix`). While a menu is open (the team menu, say) the party stays as it was until the menu closes, so a hero shows once you accept him | none |
| A cutscene | Watching a cutscene, and the zone | *cutscene*: Watching a cutscene |
| The Danger Room | Danger Room · the course's title | *dangerroom*: Danger Room |
| Play Online | *In the menus · Play Online*; in a game's lobby *Online lobby · Hosting* or *Joined*; in a zone the zone and *Online co-op · hosting* or *joined*, with the players, e.g. (2 of 4) | *online* (lobby and zone): Online co-op |

The time counts from the game's start. A loading screen keeps what was there. An update goes out at most every 5 seconds (Discord takes about five in 20 seconds). Names from the game's files in other languages or from mods (*Montaña*, *Fénix*) come through as they are.

**What's shared:** only that text: the zone, your heroes and their levels, the mode (menus, cutscene, Danger Room, online) and the number of players online. No player names, no PC, network or account details: the id Discord gets for an online party is random, made anew each time the game starts. It goes to the Discord app on your own PC through its local pipe, which shows it to whoever Discord shows your activity to (Discord's *User Settings → Activity Privacy* decides who).

**Switching it off:** in the Ultimate Legends launcher, or in `xml2-fix.ini`:

```ini
[Discord]
Enabled=0        ; no presence at all (0, false, no or off; anything else, or no key: on)
ShowZone=0       ; where you are stays private: "Playing"
ShowParty=0      ; your heroes stay private
```

Discord's own *Share your detected activities with others* switch hides it too. For the future and for testing:

```ini
LargeImage=none  ; no images at all; or another art asset's key instead of the logo (no key, or empty: logo)
SmallImage=none  ; no badges; or one asset's key for every badge (no key, or empty: the mode's own)
Game=xml1        ; which application, if the detection is wrong: xml1 or xml2 (empty: detected)
ClientId=        ; another Discord application's id (empty: the game's own)
```

Both Discord applications carry the same art: `logo`, and the badges `menu`, `cutscene`, `dangerroom` and `online`. An application of your own (`ClientId=`) needs art under those keys, or `LargeImage=none`. The pictures are the project's own art ([docs/discord-art](docs/discord-art), with their SVG sources): no game or publisher artwork.

Discord not running? The fix looks for it every 20 seconds, quietly, and connects once it starts. `xml2-fix.log` says when (`discord: connected as X-Men Legends II (discord-ipc-0)`) and lists each new presence (`discord: presence -> Act 1 · Sanctuary | Wolverine, Storm +2 · Lv 10-12`). Quitting the game clears the presence (`discord: presence cleared (the game is quitting)`; the game waits at most 1.5 seconds for it); if the game is closed any other way, Discord clears it when the fix's connection goes. It reads the game's own state once a second: the zone manager's zone and save name, the act, the party, the stats registry's names and levels, the Danger Room's course, the online session and whether a menu is open, after checking every byte it relies on is the retail build's. On any other build the presence shows the game's name only, and `xml2-fix.log` says why. Nothing the presence does can take the game down: whatever is on the other end of the pipe is held to what Discord sends (frames of at most 64 KiB, a few at a time; anything else is dropped and looked for again later), and a failure in its thread only closes the connection.

## Player testing mode

Testing tools are off by default. Add this section to `xml2-fix.ini` beside the DLL, change either switch to `1`, and restart:

```ini
[TestMode]
ForgeEverywhere=0
Hotkeys=0
KillEnemiesKey=F8
InvulnerabilityKey=F9
ReturnToStartKey=F10
```

`ForgeEverywhere=1` offers Forge at every Xtraction Point, including before his campaign unlock. When `XtractionShop=0`, it adds only Forge. `Hotkeys=1` enables:

- **F8:** defeat ordinary hostile actors in the current zone through the engine's kill routine, including their drops and death targets. Neutral/ally actors, invulnerable and undying actors, actors with event scripts, and actors already referenced by scripts are left alone to protect scripted encounters.
- **F9:** toggle party invulnerability for this game session. It starts off and does not change saved hero protection or remove protection granted by scripts. Script-forced deaths still follow the engine's rules.
- **F10:** return the living party to the nearest authored player start. The move is refused if collision checks cannot verify floor and headroom for all four arrival positions. It does not reload the zone or reset its progress.

Hotkeys work during normal play, outside menus, conversations, loading and scripted control locks. Each key acts once per press. Choose distinct `F1`–`F12` names to rebind them; the defaults avoid the game's default bindings. Check your own Advanced Controls if you have rebound keys. Steam Deck players can map these keyboard keys to buttons in their controller layout. No noclip toggle is provided: the engine's collision-off script function does not establish a safe free-flight mode.

**Either switch disables online hosting and joining**, with a dialog naming `[TestMode]`. Set both switches to `0` and restart to play online again. Key assignments alone do not enable testing mode. Player testing hotkeys do not require the automation pipe below.

## 🧪 Driving the game from a script

For automated tests (the X-Men Legends I port's test runner, for one) that need to press keys and grab frames without taking the PC away from whoever is using it. With

```ini
[Test]
InputPipe=1
PipeName=xml2-fix-input   ; the default; optional
```

the fix listens on the named pipe `\\.\pipe\xml2-fix-input` (or `\\.\pipe\` + `PipeName`): one command per line, one reply line each (`ok …` or `error …`). To drive two games at once, run them from two copies of the game folder (the game has no single-instance check) and give each its own `PipeName`: letters, digits, `-` and `_`, up to 64 of them. A name outside those rules is refused in `xml2-fix.log` and the default is used.

| Command | Effect |
| ------- | ------ |
| `tap KEY [ms]` | press and release (80 ms) |
| `hold KEY+KEY ms` | hold together, then release |
| `down KEY` / `up KEY` | hold until released (10 s at most) |
| `release` | let go of everything |
| `screenshot PATH` | save the frame the game just drew (`.png` or `.bmp`) |
| `script STATEMENT` | run a game script statement, e.g. `script unlockCharacter("storm", "")`: queued in the game's console as `runscript STATEMENT` with the spaces outside quotes dropped (the console hands runscript one word, so no spaces inside strings and no `;`); several statements join with the four characters `\n\r`; 127 characters at most with `runscript ` |
| `console COMMAND` | queue a console command as it is, e.g. `console loadmap nyc/alison/nyc1_1_3 1` (127 characters at most; the queue holds two) |
| `mouse X Y [move\|down\|up\|click]` | the mouse at client point X,Y of the game's window (`click`: move, left press, left release): sent to the game's own window procedure on its thread, through the same conversion to the game's screen as a real mouse, never the real cursor; the reply names the client and screen sizes and the point the game got. Borderless and windowed modes only |
| `chars TEXT` | WM_CHAR messages to the game's window, one per character 60 ms apart, on the window's thread: what the game's own text entry (screen name, game name) takes, since a real keyboard types through the window's character messages and the DirectInput keys above never reach it. TEXT is printable ASCII plus `\e` (Esc, cancels), `\r` (Enter, accepts), `\b` (Backspace), `\s` (space), `\` and `\xHH`, at most 128 characters. Borderless and windowed modes only |
| `status`, `ping` | `status` includes the frames per second over the last second, so a frame cap can be checked from a script |

`KEY` is a DirectInput key name (`ENTER`, `ESCAPE`, `W`, `UP`, `F1`, `NUMPAD4`, …) or scancode (`0x1C`). Every screen reads these keys, *Advanced Options* included (its widgets take key messages, but the panel makes them from the same DirectInput keyboard, so `tap DOWN`, `tap ENTER` and `tap LEFT` move and change its rows). Keys from the pipe reach the game whether or not it has the focus; the real keyboard only counts while it does, so typing in another window stays there, and in the borderless and windowed modes the game ignores the mouse meanwhile (it sees no cursor and gets no mouse messages, so moving your mouse over its window hovers nothing). Screenshots copy the Direct3D back buffer inside the game, so they work with the window covered (multisampling is off while the pipe is on). Meant for `Mode=windowed` with `RunInBackground=1`; everything the pipe does is in `xml2-fix.log`. Off without the `[Test]` section.

### Virtual pads: controllers and local co-op from a script

```ini
[Test]
InputPipe=1
VirtualPads=2   ; 0-4: pads the game sees with nothing plugged in (default 0: none)
```

With `VirtualPads=N` the game sees N Logitech Dual Actions in both of the lists it reads pads from (the engine's DirectInput 7 and the game's own DirectInput 8), whether or not a controller is connected. They're always listed in the same order, so virtual pad N lands in the game's pad slot N, which is player N's pad in the fix's layout: pad 2 pressing **Start** is player 2 joining. The pipe then presses their buttons:

| Command | Effect |
| ------- | ------ |
| `pad N BUTTON[+BUTTON] [ms]` | press and release (80 ms), e.g. `pad 1 A`, `pad 2 START` |
| `padhold N BUTTONS ms` | hold together, then release |
| `paddown N BUTTONS [ms]` / `padup N BUTTONS` | hold until released (10 s at most); `padup N ALL` lets go of everything on pad N |
| `padrelease [N]` | let go of everything on pad N, or on every pad (`release` does keys and pads) |
| `stick N L\|R X Y [ms]` | a stick at X, Y (-1 to 1, Y up): with `ms`, held that long and then centred; without, it stays there until the next `stick` for it (`0 0` lets go), `padup N ALL` or 10 s |
| `trigger N L\|R VALUE [ms]` | a trigger at VALUE (0 to 1), the same way |

`N` is 1-4. `BUTTON` is an Xbox name: `A B X Y LB RB LT RT BACK START LS RS UP DOWN LEFT RIGHT` (`LT`/`RT` as buttons pull the trigger all the way). They go through the same Dual Action layout as a real pad, so `A` is the Dual Action's button 2, the menus' accept and Attack, and the D-pad is its hat. Taps, holds and timed sticks answer once they're over and the game has read the pad in the meantime, or with `error …` if it hasn't (a pad the game doesn't have, say); `status` adds the pad count, each pad's reads and what the pipe holds.

Virtual pads **replace** real controllers rather than joining them: while `VirtualPads` is set, the game's lists show no real controller, and XInput pad N's input goes into virtual pad N while the game has the focus. So `pad 1` is always the game's pad 1, whatever is plugged in, wakes up or goes to sleep during a run (the game re-lists its pads every few seconds and moves them between slots when the list changes), a real pad still plays as the same player, and a test game in the background never takes the pad someone is using in another window. The virtual pads have no force feedback, and they report state only (no buffered input, which the game doesn't use). The game remembers its pads by the GUIDs in `Controls\Gamepads`, as it does for any pad; a real one plugged in later simply takes a free slot again.

## 📦 Mods

Mods for XML2 usually replace some of the game's files: a costume's skin, a hero's stats, a zone. Copied into the game folder they overwrite the originals, and taking a mod out means reinstalling the game. With the fix, each mod goes in a folder of its own under `mods` instead, laid out like the game folder, and the game's own files stay as they are:

```
X-Men Legends II\
  XMen2.exe
  dinput.dll
  mods\
    load-order.txt
    Better Costumes\
      Actors\0101.igb
    Harder Bosses\
      Data\npcstat.engb
```

When the game opens a file for reading, the fix looks in the mods first: a mod's file with the same path wins over the game's. `mods\load-order.txt` decides which mod wins when two have the same file (the later line wins) and which are on:

```
# lowest priority first; later lines win

+Better Costumes
# "-" keeps a mod in its place but switched off
-Harder Bosses
```

A folder that isn't listed loads after the listed ones, in alphabetical order, switched on; folders whose names start with `.` are skipped, and so are a mod's own `mod.json`, `readme.txt` and `readme.md` at its top level. The file is UTF-8 (a byte order mark is fine). The [Ultimate Legends launcher](https://github.com/ChronoRixun/ultimate-legends) has a Mods section that adds mods from a `.zip` or a folder, switches them on and off and changes the order, in this same file.

The mods are read once, when the game starts: add or change one, then restart the game. A file that exists only in a mod is found when the game asks for it by name, but it doesn't show up when the game lists a folder's contents with a wildcard. Saves, settings and screenshots are written where they always are (see `SaveFolder` below for a mod that wants its own).

It works by hooking the game's file lookups for reading (`CreateFile`, `GetFileAttributes`, `FindFirstFile` and the C runtime's `fopen` / `_findfirst`) in `XMen2.exe` and the engine's libraries; writes are never redirected. With no files under `mods`, nothing is hooked. `xml2-fix.log` lists each file a mod replaces, once (`mods: CreateFileA ... -> mods\Better Costumes\...`); `[Debug] LogFiles=1` adds every other file the game opens ([Troubleshooting](#-troubleshooting)).

### Bigger zones

The game keeps the skins and animation sets of the characters it has loaded in a table of 40 slots, and the names of every loaded resource in a table of 450. When a zone needs a 41st slot the game gets nothing back, without a word, and crashes at the first animation of the character that didn't get one. Leaving a zone frees its slots, but characters loaded on demand stay until the main menu, so a long session can creep up to 40 and crash in a zone that loaded fine an hour earlier. A mod with crowded zones hits it sooner. `[Limits]` raises both tables:

```ini
[Limits]
ActorSlots=127       ; 41 to 127 actor slots (the game's own: 40)
ResourceNames=1024   ; 451 to 4096 resource names (the game's own: 450); with ActorSlots above 40 and no ResourceNames: 1024
ItemEnhancements=512 ; 376 to 1024 item enhancement records (the game's own: 375)
FightStyles=32       ; 20 to 32 fighting/power styles and movesets (the game's own: 19)
EffectCurves=3600    ; 901 to 16384 effect curves (the game's own: 900)
MoveTriggers=64      ; 20 to 127 triggers per move (the game's own: 19)
AttachedPowerups=256 ; 256 attached powerups (the game's own: 128); only 256
VFNodes=256          ; 256 virtual-function nodes (the game's own: 192); only 256
EntityCapacity=1     ; 32 actor / 768 generic / 1024 World entity handles (the game's own: 32 / 224 / 256); needs [Save] Format=lc
IGBCache=1024        ; 201 to 2048 IGB (model file) cache records (the game's own: 200); with no ResourceNames: 2048
ActorPools=124       ; E4 stage 1 (1.9.0-beta.1): path, shadow and delayed-damage pools 32 -> 124 (only 124)
```

Nothing changes without the keys. Every slot takes a name, so `ResourceNames` is raised to at least 450 plus the extra slots, and the actor table only grows together with the name table. 127 is the most the game's code can count to: sixteen of its checks compare the slot count as a single signed byte. The X-Men Legends I port uses `ActorSlots=127` and `ResourceNames=1024`. It works by moving the actor table into a block of the fix's memory that the game's own constructor builds and its own destructor tears down, and by building a bigger name table with the game's own constructor where the game's getter looks for it, all before the game's start-up asks for either, and after every byte it relies on is checked against the retail build. All or nothing: on any other build the game keeps both tables, a value out of range is ignored, and `xml2-fix.log` says why. The test pipe's `status` shows how full they are (`actors 23/127; names 301/1024; ...`). **The IGB cache.** Every model file the game has precached - a zone package's models (the zone's own map last), motion paths, effect models, HUD heads, on-demand loads - is a record of one cache of 200. When it is full the game gets nothing back: a model is missing, or the zone's own map fails to load and the game reloads the previous zone with no message. `IGBCache` raises it the way `ActorSlots` raises the actor table (the same template: the game's own code builds, uses and tears down a bigger copy in the fix's memory), with its 82 numbers, four references and the cache's three calls of a shared bit scan (cloned) checked against the retail build first. Every record also takes a resource name, so the name table comes along (2048 without `ResourceNames`), and each record's models take model handles - raise those too with `[Engine] ModelHandles=8192`. Online it is gameplay-agreement rule 31 (IGBCache): every player needs the same value. `status` shows `igb 412/1024` ([details](docs/igb-cache.md)). The startup log also reports whether the exe runs large-address-aware and the highest address Windows will reserve. With a large-address-aware exe (the Legends Classic build's) the fix keeps the last 64 KB below 2 GB reserved so no block straddles 2 GB, the test pipe's `status` shows how much is in use above 2 GB, and a crash writes one line with the address-space state ([details](docs/address-space.md)).

**Item enhancements.** The game keeps every `<enhancement>` of `Data/items` - the prefix, suffix and `tr_item` affixes, then each item's own bonuses - in a pool of 375 records, and stops loading the table at the item whose enhancement would be the 376th: that item and every item after it never exist (a pickup naming one vanishes as it spawns). XML2's own table uses 374 of the 375, so a mod can add one enhancement before its items start disappearing; the X-Men Legends I port's 19 Danger Room rewards lose 18. The table cannot be trimmed to make room: saves store the record numbers of every item's bonuses, so anything that moves an existing record corrupts saved gear. `ItemEnhancements` grows the pool instead: the records and their bitmap move to the end of a bigger item manager (the game allocates it at its first use, with the size the fix wrote), the 41 instructions that reach them or count to 375 get the new numbers, and the pool's bit scan, which the game shares with an unrelated set, is cloned with the new size for the pool's one use of it - all before the game's start-up, after every byte it relies on is checked against the retail build. Existing record numbers stay what they were, so saves made before are unchanged; a save that holds an item from the new records needs the key set when it is loaded. One thing the pool does not widen: the game's random affix pickers keep room for 375 prefixes and 375 suffixes on the stack (two arrays the fix can't resize), so a mod's `prefixes` and `suffixes` sections must stay at 375 entries each or fewer, whatever the pool holds; the fix checks both counts when the table has loaded and warns in `xml2-fix.log` if either is past 375. The X-Men Legends I port uses `ItemEnhancements=512`. On any other build the pool stays at 375 and `xml2-fix.log` says why; `status` shows `items 374/512`.

**Fighting and power styles.** A zone, its enemies and the party share a registry of 19 style files, including fighting styles, power styles and secondary movesets. When it fills, a later hero can lose their powers even though the files and talents are present. `FightStyles=32` gives the registry room for 32 distinct styles. The game allocates a larger manager; its tree nodes, free ring, style objects, bitmaps and following fields use the expanded layout. Every affected instruction is checked before any write. Missing or `FightStyles=19` keeps the stock limit; values outside `19..32` are logged and ignored. This limit is independent of the other three keys. The test pipe reports `styles 20/32`. See [the layout and verification notes](docs/fight-styles.md). New in 1.3.1.

**Effect curves.** Every loaded effect keeps its animation curves (a particle's size, transparency, rotation over its life) in one pool of 900. A zone's effects and the effects of a four-hero party can need more, and when the pool is full the game hands out an empty curve without a word: the effects loaded last are drawn without their particles - a fire is only a faint glow that still burns, or a hero's power loses its particles. `EffectCurves=3600` gives the pool room for 3600. It moves into a block of the fix's memory that the game's own code builds and tears down; every instruction that carries the old size or the old address is checked before anything is patched, and on any difference the pool stays at 900. Curves are not written to saves. The test pipe's `status` reports `curves used/capacity`. [docs/effect-curves.md](docs/effect-curves.md) has the layout, the patch list and the measurements.

**Attached powerups and callbacks.** `[Limits] AttachedPowerups=256` and `VFNodes=256` independently enlarge the native 128-attachment and 192-callback-node pools. At capacity the game silently omits a new attachment or callback. Only 256 is accepted; absent keys write nothing. Installed capacities participate in online agreement as rules 61 and 62. [Layout, diagnostics and verification](docs/power-pools.md).

**Actor pools (E4 stage 1).** `[Limits] ActorPools=124` grows the three pools XMen2.exe sizes for 32 actors - the path finder's paths, the blob shadows and the delayed-damage records - to 124, in one checked transaction over 367 audited retail operands with five null-team guards; actor, controller and team counts and the save layout stay the game's own. Only 124 is accepted. Online it is requested-only gameplay rule 44 (ActorAI, `{32,4,124|124<<16,1}`); absent writes nothing. The test pipe's `ACTOR_POOLS` reports each pool's peak and how often the stock 32 would have refused. It has not been played yet; Legends Classic 0.4.1-beta.1 does not write it by default ([details](docs/actor-pools.md)).

**Entity capacity.** `[Limits] EntityCapacity=1` raises the engine's entity domain to 32 actor / 768 generic / 1024 World handles ([docs/entity-capacity.md](docs/entity-capacity.md)): the stock generic arena refuses every prop, projectile or trigger past the 224th live one without a word, which is why crowded rooms lose objects and the HAARP freeze gun never fires. All of it is installed as one checked transaction (535 guards, 31 region hashes) before the game's own code runs; it needs LC saves, marks its saves with a required-feature bit a retail-layout build refuses, and refuses online peers of another layout at admission (GCAP; the receive-lifecycle hooks of the design are not installed, see [the plan](docs/entity-capacity-phase-a-plan.md) deviation 17). If the raise cannot be installed - `[Save] Format=lc` is missing, the executable's entity code is not the expected retail code, or something else loaded first - the capacity alone falls back to stock and everything else installs: the game tells you once at startup what failed and what to do about it (the ini line, the retail `XMen2.exe`, other loaders), and that saves made with the raised capacity can't be loaded and online play is closed for that session.

**Script functions.** The game resolves its scripts' function names through a tree of 320; with the fix's own functions for the X-Men Legends I port the 320 are full, and a function registered past them is dropped without a word, together with every script line that calls it. `[Limits] ScriptFunctions` (1024 by default while `[Game] ForcedTeams` registers the fix's functions, otherwise the game's own 320) keeps the tree and every name's place in it, and resolves the names past it from a table of the fix's: two code sites of the registration and the compile-time lookup, one checked transaction before the game's code runs; on any other build the game keeps its 320 and `xml2-fix.log` says why. Nothing is saved or sent. [docs/script-functions.md](docs/script-functions.md) has the details.

**Triggers per move.** `[Limits] MoveTriggers=64` gives each native move a preallocated handle side array. Missing key or 19 keeps
stock behavior; invalid values are logged and ignored. The port needs 27 for its largest restored burst;
64 leaves 37 spare slots. The count and all other native move fields stay at their existing offsets.
The constructor, copy, lookup, reset and destruction paths share the handle side storage. Actor timing
initialization, pause, dispatch and cancellation also expand; the first nineteen native timer fields are
mirrored byte for byte. Stack packets retain their native layout; no save format changes.
The patch refuses unexpected bytes or an already-created move pool. See [move-triggers.md](docs/move-triggers.md).

### Classic main-menu backdrop

`[Game] ClassicMainBackdrop=1` enables the original main-room diffuse textures for a classic
front end; the default is off. The guarded engine hook applies only to known opaque room
shaders in `menu/main_back` with the original reflection value. It preserves the reflection
pass and the lit menu logo. Unsupported engine exports, instruction bytes or pass layouts
leave retail rendering in place and write a diagnostic to the log. No save data changes.

Shaders must also belong to the retained directory loaded for `maps/menu/main_back.igb`.
Each check uses the directory's current resolved object references; the zone and a matching
label alone cannot select another asset's shader. One room-directory reference is retained
until replacement, when the previous reference is released. Allocation/protection failures
are logged. The same original room remains bright behind native PC Options.

`[Game] ClassicMainPanelBounds=1` (default off) makes the classic menu's eight hit regions
cover their visible panel widths. Overlapping borders are divided at row midpoints; Online
and Quit remain separate. Local offsets follow the rectangle changes to retain text centering.
The MAIN_MENU update and complete item layout are guarded. Stock menus retain their bounds.

### Character ladder paths

Legends Classic derives descent paths from the player's original ladder animations.
`[Game] CharacterLadderPaths=1` lets characters evaluate those two paths with the
native movement timer. It is off by default, checks the retail engine before hooking,
and does not enable arbitrary paths on characters. Both the builder conversion and
this companion are required. See [implementation and validation](docs/character-ladder-paths.md). New in 1.3.2.

### Geometry sharing

When the game loads a skinned model, it looks for one already loaded with the same geometry and shares it instead of keeping a second copy. Its comparison checks the vertices' positions and weights but not their packed blend indices (which bones each vertex follows), so two models that differ only there end up sharing one, and one of them is drawn with the other's bones. In the X-Men Legends I port, that turns some characters' black outlines into large spikes. Nobody has seen it happen in XML2 as it ships.

**This key is for the port, which sets it itself, and for mods; for XML2 as it ships, leave it out.** Like the other `[Game]` keys, it does nothing until it is set:

```ini
[Game]
GeometrySharingBlendIndices=1   ; skinned models share geometry only when their blend indices match too
```

With it, a model whose packed blend indices differ from a candidate's is not shared with that candidate, and the game goes on looking for one that matches; models with the same indices share as before. The model files are not changed. It works by hooking the game's loop over the candidates, after every byte it relies on in `XMen2.exe`, `libIGGfx.dll` and `libIGAttrs.dll` is checked against the retail build; vertex layouts the fix doesn't know (other array versions, extended formats) and data it can't read keep the game's own comparison. On any other build nothing is hooked. `xml2-fix.log` says whether it is on, off (no key, or `0`) or unavailable, and why; the test pipe's `status` adds `geometry sharing on; geometry comparisons ...; geometry rejected ...; geometry fallback ...`. More distinct geometry can use more memory; the fix doesn't raise any limit for it.

## 🧬 Mods with their own campaign

For total conversions that bring their own story, roster and saves (the X-Men Legends I community port, for one). **These keys are for mod makers and the port, which sets them itself; for XML2 as it ships, leave them out.** Each key does nothing until it is set:

```ini
[Game]
NewGameTeam=wolverine     ; New Game's party: up to four heroes, comma separated; missing slots stay empty
ResetUnlocks=0            ; 0: New Game unlocks no heroes (the mod's scripts unlock them)
SaveFolder=X-Men Legends  ; saves, settings.dat (hero unlocks) and screenshots in Documents\Activision\<SaveFolder>, not X-Men Legends 2's
WindowTitle=X-Men Legends ; the game window's, its taskbar button's and alt-tab's name instead of X-Men Legends 2
NewGamePlus=0   ; 0: New Game never offers "use saved game statistics" (after a win on Normal); it starts with the defaults
ForcedTeams=1   ; 1: the mod's scripts seat the parties its missions want; 0: they open the team menu
AddHero=0       ; 1 (with ForcedTeams=1): addHero seats a hero mid-level - experimental
JoinHero=1      ; with ForcedTeams=1, the default: joinHero adds a hero to the party with a reload on the spot; 0: it reports off
PostgameScript=x1/menus/postgame   ; after the end credits, Scripts\x1\menus\postgame.py instead of XML2's last zone
EndHeroUnlock=0 ; 0: the ending unlocks no hero and shows no "Deadpool is now unlocked" popup
MainMenuItems=button1,button2,button3,button4,button5,button6,button8,button7   ; the main menu's own item names (mouse, Quit, an 8th item)
ReviewStats=0   ; 0: the Review menu has no Stats tab (Screens, Cinematics, Comics, Concepts)
Xtract=0        ; 0: an Xtraction Point's menu has no "Xtract" (XML2's world map); title, Change Team and Save stay
XPCurve=xml1    ; X-Men Legends I's level table (cap 45) and kill XP; xml2 or no key: the game's own
BreakRule=xml1  ; X-Men Legends I's rule for breaking objects (a punch no longer breaks what it kept for powers); xml2 or no key: the game's own
PlacementCrush=xml1  ; objects settled on the floor (at a zone's load, or 0.5 s after a spawn in play) no longer crush each other; xml2 or no key: the game's own
DoubleHeal=0  ; X-Men Legends I's packs: a health or energy pack never heals double (nor plays the double sound); 1 or no key: the game's own chance
AutoAdvance=1   ; a conversation line the mod marks goes on by itself once its voice has played (on by default)
ReplyVoices=1   ; a chosen reply's voice plays out before its answer (on by default; the game cut it one frame in)
ReplyCursor=1   ; a reply menu come back to keeps a reply highlighted (on by default; the game's clamp lost it)
ConfirmationRelease=0 ; opt-in: a popup's accept binding must be released before it can answer another popup
ExplosiveFirstHit=1   ; an explosion is a new attack for the victim its projectile already hit (X-Men Legends I's rule)
RankCosts=1           ; a talent rank costs its <level cost> skill points (X-Men Legends I's Xtreme / Legend ranks: 2)
LevelSkillPoints=xml1 ; 2 skill points on every 5th level, 1 on the others (X-Men Legends I's rule)
LevelStatPoints=xml1  ; 8 stat points on every 5th level, 4 on the others (X-Men Legends I's 2 / 1 on the port's x4 stat scale)
NpcPowerRule=xml1     ; enemies pay energy, decide every 2 s at half energy, use X-Men Legends I combos, and a hit reaction spends the combo
NpcSemiAuto=xml1      ; X-Men Legends I's weapon brain for the [NpcSemiAuto] rows (needs NpcPowerRule=xml1; the port's builder writes both)
ObjectWorldImpact=xml1 ; zero ordinary landing damage against non-physical targets
StunRule=xml1         ; original party-hero stun timing and reaction ownership
DeathSwitchClear=1    ; the hero handed a dead hero's controller stops the walk its AI had started (X-Men Legends I's hand-over)
Xml1MasterMold=1      ; X-Men Legends I's Master Mold fight: shield, cores, platform and floor attacks (needs Xml1MoldStage)
Xml1MoldStage=x1v02:1:5   ; the saved flag that holds the fight's stage, as flag:first_bit:width (the port's builder writes it)

[Save]
Format=lc       ; the LC save format: saves in SaveLC as .lcsave files with permanent identities; the old saves converted once
```

**The LC save format.** XML2's own save file stores every item, talent, objective and zone object by its position in the tables the game loaded, so a campaign that keeps growing (the X-Men Legends I port) turns every older save into another save. With `Format=lc` the game's own serializer and loader are left alone, and the one object that moves their stream to and from the disk - the memory card's nine file methods - becomes the fix's: a slot is read from `SaveLC\saveslot<N>.lcsave` (the library rebuilds the engine's stream from permanent identities), written there atomically with a backup, listed from the file's own description; the profile goes to `SaveLC\profile.lcsave`. At the first file operation the build's tables (`Data\lcsave\catalogue.lcc` and the bind files beside the data files) are loaded and verified - when they don't verify, nothing is read or written in either folder and the slot list says why - and the old `Save` folder is converted once, with a ledger (`SaveLC\legacy-import.txt`); the originals are never written. A save made before a hero got a talent gets it on load at rank 0. See [the disk seam, the start-up and what stays undone](docs/save-format.md). A save written by a newer fix is never overwritten by an older one: it is kept as `.lcsave.newer`.

**X-Men Legends I's Master Mold.** In the first game Master Mold raises a shield that only falls when his warp
cores are destroyed, attacks from his platform and the floor on his own timers, and calls in sentinels; XML2's engine
has none of that, so the port's fight was won on damage alone. `Xml1MasterMold=1` runs his original controller on the
game's own services (its AI states, the shield and blaster nodes, the beam that hits the cores, the catwalk), with the
first game's timing. The fight's stage is kept in a flag the save already holds, which `Xml1MoldStage` names (the
builder writes it), so a save made mid-fight loads back into the same stage; without a valid binding nothing is
installed and the fight stays as before. Online, every player's game runs the controller in step, and a partner
without the same setting is refused at join ([the agreement](#-online)). Details: [docs/xml1-controllers.md](docs/xml1-controllers.md).

**Explosions' first hit.** In X-Men Legends I a grenade or a thrown object that hits someone and then explodes hurts
them twice: the explosion is a new attack. XML2 can treat the explosion as the same attack, so its first victim takes
only the contact hit; `ExplosiveFirstHit=1` gives the explosion the first game's new attack every time. Nothing about
the objects or saves changes ([docs/explosive-first-hit.md](docs/explosive-first-hit.md)).

**X-Men Legends I's rule for breaking objects.** Both games refuse a hit on an object when the attack's damage level is below the object's `structure`, but XML1 counts structure from 0 to 10 and a melee hit's level up to 9 (the attack's authored level, plus 3 / 6 / 8 for Might rank 1 / 2 / 3, plus the `damageLevel` affecter), while XML2 clamps structure to 0..2 and caps the melee level at 1. A plain punch is level 1 in both, so in XML2 it breaks everything that can be broken at all, and a port that keeps XML1's sturdier walls breakable lets a punch open what XML1 kept for powers. With `BreakRule=xml1`, an object whose entity definition carries `xml1structure="N"` (XML1's own number, next to the `structure` the game reads) is damaged only by a hit of at least level N on XML1's scale; an object without the attribute, and everything about characters, is as before. The fix reads the attribute with the game's own reader where the game reads `structure`, works out XML1's level where the game works out its own (and hands the game's own result back unchanged), and adds the comparison at the object's damage gate: three hooks, after every byte they rely on is checked against the retail build. Neither the hit's level byte nor any structure byte changes, so attacks do to enemies exactly what they did, and nothing is saved. On any other build objects break by the game's own rule and `xml2-fix.log` says why; the test pipe's `status` ends with `break rule xml1; object hits judged ...; refused ...; without xml1structure ...`. See [the rule, the hooks and what stays the game's](docs/break-rule.md).

**Settling objects without crushes.** When a zone loads, and 0.5 s after anything spawns in play (a death drop, a script's prop), the game settles the object on the floor, and an object touching another there may "crush" it: a 1,000,000-damage hit that breaks the lighter piece or, where the hit is refused, still plays a hit sound. The first game's furniture is sometimes authored overlapping (a desk chair tucked under a desk), so entering a room could play hits from nowhere. With `PlacementCrush=xml1` a touch during a settle does nothing, as in the first game, which never settles; other touches in play keep the game's rule. See [what changes and how it was measured](docs/placement-crush.md).

**The main menu.** The game's main menu finds some of its items by XML2's names: its mouse handler hit-tests only the items named `label_option04`..`label_option09`, `debug_text`, `debug` and `debug_focus`, and Quit is whatever item is named `debug_text` (the game gives it the text "Quit" and quits when it is accepted; no console command or script function quits). A mod whose menu names its items otherwise lists its names in `MainMenuItems`, in that order: the first six are the mouse's slots, the seventh is Quit, the last two the Quit button's models (a click on them counts as Quit). A name left out keeps the game's. A menu with one item more than XML2's gives that item the eighth name: the eighth slot is then a mouse slot like the first six (a click focuses and accepts that item, not Quit), and only the ninth is still a model of the Quit button. The X-Men Legends I port uses XML1's menu, its text on `button1`..`button8` with Play Online (`usecmd="openmenu online"`) on `button7` and Quit on `button8`, so its list is `button1`..`button6`, then `button8` for Quit, then `button7` for the eighth slot. An older fix (before the eighth slot) takes an eighth name as a model of the Quit button: a click on that item quits the game, so give it seven names at most. Every other button does its job through its own `usecmd`, so keys and the pad work without the key; the mouse and Quit need it. The Danger Room's story-level-6 gate and Play Online stay on items named `label_option06` / `label_option09` (the game compares the focused item's name with those two itself), so a menu that renames its Danger Room item gives it XML2's line `set drmode 1;openmenu danger_room` as its `usecmd`, without the gate. Names are letters, digits and `_`, at most 31 characters, and no two slots may end up with the same item. It works by pointing the 19 pushes of those names in the main menu's code at the fix's copies (and, with an eighth name, the mouse handler's `cmp edi, 6` - which sends a click on slots 6 to 8 to Quit - at 8), after every byte it relies on is checked against the retail build; the item parser and another menu that push the same strings are left alone. On any other build, or with a list the rules refuse, the menu keeps XML2's names and `xml2-fix.log` says why.

**The Review menu's Stats tab.** XML2's Review menu has five tabs - Screens, Cinematics, Comics, Concepts and Stats - and its Stats page counts the collectibles of XML2's five acts, a number that is in the game's code (a mod's review data can't change it). `ReviewStats=0` is for a campaign whose Review had no such page (X-Men Legends I's had the other four): left / right, the pad and the mouse go round the four, and the one way a script could open the Stats page alone (`set reviewmode 4`) opens all four instead. The menu file still draws what it has, so the mod's review menu leaves the Stats tab's two items out (`option05_text` and its backdrop `option05_focus`; the game finds the tabs by name and skips one that isn't there); the X-Men Legends I port's does. It works by changing five one-byte numbers in the Review menu's own code (the tab change's wrap, 5 to 4 and 4 to 3; the mouse's tab count; the two `reviewmode` range checks), after every byte it relies on is checked against the retail build; on any other build the menu keeps its five tabs and `xml2-fix.log` says why.

**New Game+.** Once a win on Normal has unlocked Hard (the end credits record it in the profile), choosing a difficulty at New Game no longer starts the game: XML2 first asks whether to load character statistics from a saved game or use the default ones. `NewGamePlus=0` is for a campaign that had no such choice (X-Men Legends I asked for neither a difficulty nor statistics): New Game starts at once with the default statistics, as it does before Hard is unlocked. The profile, the Hard option and everything else stay as they are. It works by turning the one branch in `setDifficultyLevel` that tests the profile into a jump to its normal start, after every byte it relies on is checked against the retail build; on any other build New Game keeps the choice and `xml2-fix.log` says why.

**The Xtraction Points' Xtract choice.** XML2's Xtraction Point menu always offers Xtract, which opens the world map of its five town centres. X-Men Legends I's menu (the title, Change Team, Save and Load, and the Danger Room, the Healer and the Forge when they're on offer) had no world map; the port keeps XML2's town centres in its zone data because the engine's extraction needs them there, not to offer them. `Xtract=0` is for a campaign without one: the menu offers the title, Change Team and Save only, from the first mission on. It works by jumping over the block of `extractionPoint`'s code that adds the choice (two bytes; the menu's other choices, the world map and the town centres' zone data stay as they are), after every byte it relies on is checked against the retail build; on any other build the menu keeps Xtract and `xml2-fix.log` says why. New in 1.3.2.

**After the credits.** When a campaign ends (the credits menu opened with `endgame="true"`, as XML2's `credits_end` is), the game saves once the credits have rolled and then loads XML2's last zone, `act5/egypt/egypt6`. With `PostgameScript` the credits run that script instead, `Scripts\<name>.py`; the save still comes first, and the credits opened from the main menu are unchanged. The name is the script's path under `Scripts` without `.py`: letters, digits, `_` and `/` only, at most 117 characters (the game's console takes the line `runscript <name>` as one word, 127 characters at most). The X-Men Legends I port's plays XML1's closing movie and goes back to the main menu:

```python
startMovie("r505", "s")
waitsignal("s")
mainMenuExit()
```

It works by pointing the one push in the credits menu that hands the console XML2's line at a line of the fix's own, after every byte it relies on (the credits menu's two end-of-game steps, the console, `runscript` and the script loader) is checked against the retail build; on any other build, or with a name the game couldn't read as one, the credits load `egypt6` as before and `xml2-fix.log` says why. The log also warns when the script isn't in the game folder or under `mods`.

**The hero the ending unlocks.** Once the credits have rolled, XML2's ending records the win in the profile (and unlocks Hard after a win on Normal), then unlocks Deadpool and, below Hard, stops the credits with the popup *Deadpool is now unlocked and available to play.* A campaign whose ending unlocks nobody (XML1's) sets `EndHeroUnlock=0`: the win, Hard, the end-of-game save and `PostgameScript` stay, the unlock and its popup go. It works by turning the call that starts the unlock (0x5b1d4a) into a jump past the popup, after every byte of that step is checked against the retail build; on any other build the ending stays as it is and `xml2-fix.log` says why.

**The window's title.** The game names its window (and so its taskbar button and its alt-tab entry) *X-Men Legends 2*. `WindowTitle` gives it another, printable ASCII, at most 127 characters. The same string is the game's registry key and the start of its save folder, so it isn't changed: the engine's two calls that title the window (`CreateWindowExA` and `SetWindowTextA` in `libIGDisplay.dll`) pass the new one, for the game's window only, in every display mode.

**X-Men Legends I's levels.** XML2's levels go to 99 on a roughly cubic curve (level 40 at 1,988,935 XP); XML1's go to 45 on an exponential one (level 40 at 125,847,705), and its kills are worth more the higher the enemy. A campaign that carries XML1's XP amounts - objectives worth 2,000,000, script awards, npcstat `xpaward` - takes a level-1 hero to 40 with one objective on XML2's curve. With `XPCurve=xml1` the game uses XML1's: its level table and cap, from XML1's own code (`default.xbe`); a kill worth 2.5 × (4/3)^(level − 1) XP, with no party-level multiplier; half of each kill to every hero, the bench included (XML2 gives the bench 1 XP); 3 × (half + 1) more to each hero in the party, an AI teammate that didn't make the kill a share of that by its distance (all of it close by, a third at 300 units, nothing beyond). XML2's level-up code, XP bars, level-up popups and skill points work on the new table unchanged; everything that carries the cap 99 (the level recompute, level-up by N, the most XP a hero can have, the shop's level-up item, the every-hero-to-the-top cheat) gets 45. The Danger Room's fixed level 30 and Hard's start at 45 are within XML1's cap and stay. It works by pointing the game's one read of its level table at XML1's in the fix, writing the new cap into those instructions, jumping the kill XP function to the fix's, and changing the kill's share code in place (19 sites), after every byte it relies on is checked against the retail build; on any other build the game keeps its own curve and `xml2-fix.log` says why. Levels in a save made on the other curve follow the new table from the hero's next XP gain.

**X-Men Legends I's combat numbers.** Most of what makes the port easier than the first game is the engine's formulas, not the data: XML2 gives an enemy 3 health per body point (X-Men Legends I: 10), a hit 0.05 per strength point (0.1), lets a slow enemy land 5 % of its punches on a hero where XML1's formula lands 65-80 %, gives power attacks the stat bonus XML1 withheld from them, rounds every bonus up where XML1 rounded down, and has no damage from the talent `might` (XML1: 5 % a rank). The `[Balance]` section restores each of these from the ini, one key each; a key that isn't set leaves that part of the game exactly as it is, so the port can tune them one at a time. The port's builder writes the section for a balance build (and gives such a build its own `[Online] GameVersion`, `X1.1`, so its lobbies don't mix with other port builds'). The character stats screen's help text follows the same keys: its Body and Strike helps state the configured health-per-body and per-strike bonus at runtime (the ini is the player's, so the DLL rewrites the fetched text, never the data file) - [details](docs/stat-help.md). Every key is checked against the retail build before anything is written; on any other build that key's part stays the game's own and `xml2-fix.log` says why. [Details](docs/balance.md).

```ini
[Balance]
EnemyHealthPerBody=10   ; 1 to 50: health per body point of every character whose stats the mod didn't scale (the game's own: 3)
HeroStatScale=4         ; 1 to 8: what the mod multiplied its heroes' four stats by (the port: 4)
NativeStatHeroes=ProfXAstral,ProfXGladiator   ; herostat entries it didn't scale
StrengthBonus=0.1       ; 0 to 1: a hit's bonus per strength point (the game's own: 0.05); scaled heroes get it per HeroStatScale points
MindBonus=0.1           ; 0 to 1: the same for mind, on mental and telekinetic attacks (the game's own: 0.01); also what the stats screen shows
MightBonus=0.05         ; 0 to 0.5: every hit x (1 + this x the attacker's rank of the talent might), ranks above 3 as 3 (the game's own: nothing)
PowerAttacks=xml1       ; xml1: an attack with DamageScale="x1power" gets no stat bonus and never misses, as XML1's power attacks (xml2 or no key: it is `normal`)
HitChance=xml1          ; xml1: XML1's melee hit chance, (30 + the attacker's speed and level - the defender's) x 2.5 %, at least 10 % (xml2 or no key: the game's own)
Rounding=xml1           ; xml1: a hit's stat and affecter bonuses are worked out on the roll and rounded down, as XML1 does (xml2 or no key: each rounded up)
```

For tuning: `HitChanceBase` (0 to 60, XML1's 30: 75 % at equal speed and level) and `HitChancePerPoint` (0.001 to 0.1, XML1's 0.025) change the formula's two numbers; `HeroStrengthBonus` and `HeroMindBonus` (0 to 1, per stored point) set the scaled heroes' bonus apart from the enemies'; `HeroHealthPerBody` (1 to 50) gives the scaled heroes another number than the game's 3 (a hero's saved health is clamped to the new maximum when a save loads). `EnemyHealthPerBody=3`, `StrengthBonus=0.05`, `MindBonus=0.01`, `MightBonus=0`, `PowerAttacks=xml2`, `HitChance=xml2`, `Rounding=xml2` give the game's own behaviour back key by key. A scaled hero is a herostat character whose name isn't in `NativeStatHeroes`; an allied NPC or an enemy copy of a hero is an npcstat character and counts as unscaled. The stats screen's attack and defense ratings are XML2's display either way; with `HitChance=xml1` they no longer decide the roll. The test pipe's `status` reports what was applied (`balance health=10/3 str=0.1/0.025 ...`). Nothing is saved: stats, levels and XP stay as they are in the data and in a save; an enemy's current health in a saved zone is an absolute number, so one saved at 29 of 29 comes back at 29 of 40 once the key is on.

**Conversations written for the other engine.** Three things XML2's conversation code does that X-Men Legends I's data was not written for; each is on unless its key is `0`. `AutoAdvance` changes nothing for XML2's own conversations (none of its lines carries the mark); `ReplyVoices` and `ReplyCursor` do reach them - XML2 has six voiced replies (Storm's and Emma Frost's), which now play out, and 35 conversations whose hub menu could come back with nothing highlighted, which now keep a reply highlighted.

- `AutoAdvance`: XML2 waits for accept after every line. X-Men Legends I flagged its tour, walk-and-talk and cutscene lines to run without the player (`runWithoutUser`), which XML2 never reads; it does read each line's `timeDelay` and then never uses it. A mod marks a line with a **negative** `timeDelay`: the fix lets it go on by itself once its voice has played and ended (or, with no voice to wait for, after that many seconds), only when exactly one reply is on offer, never inside the game's own first-second lock-out, never with a menu up. A menu of two or more replies is never picked for the player. Retail data has no negative `timeDelay`.
- `ReplyVoices`: when a chosen reply has a voice, XML2 starts it and stops it one frame later (XML2 has six voiced replies, X-Men Legends I 239). The fix lets it play out, with the menu still up; accept skips it.
- `ReplyCursor`: a reply menu come back to by a `tagJump` with its previous pick now hidden highlights nothing, and accept does nothing until up or down is pressed (XML2's own hub menus have it too): the menu builder stores the visible count as the cursor. The fix stores the last visible reply instead.

It works by pointing one call (the accept check), one call (the pending reply's voice) and one store (the cursor) in the conversation system's code at the fix, after every byte they rely on is checked against the retail build; on any other build the conversations stay as the game has them and `xml2-fix.log` says why. Every line that goes on by itself and every reply voice waited for is logged.

**Forced parties.** XML2 always lets the player pick the team. X-Men Legends I often didn't: Magma alone in the mansion, flashbacks with fixed heroes in period costumes, Cyclops joining mid-level. With `ForcedTeams` set the fix adds ten functions to the game's script language (`addSkillPoints` and `addStatPoints` are for pickups rather than parties; both are registered with the rest and work whatever `ForcedTeams` says):

| Function | Does |
| -------- | ---- |
| `xml2fixFeature("forcedteams")` | 1 when `ForcedTeams=1` (`"addhero"`: `AddHero=1` too; `"joinhero"`: `JoinHero` isn't 0; `"skillpoints"`: always, the functions being there), else 0 |
| `seatParty("magma", "", "", "")` | the party becomes exactly these heroes (herostat heroes only; empty strings are empty slots); the script's next statement loads the zone. A seated hero who has fallen (benched while down) has their saved vitals reset and spawns standing, as at the first game's mission starts |
| `setSkinset("civilian", "magma")` | the costume for the listed heroes that have it, default for every hero in a mission costume (default, 60s, 70s, weaponx, civilian); a player's own pick (astonishing, aoa, future, winter) stays |
| `pushParty("_ACTIVE_HERO_")` | saves the zone, the party and that hero's spot on the game's side-mission stack (two at most), before a flashback |
| `popParty("mansion/man2/subbasement2")` | back to the saved zone, party and spot; with nothing saved, the team menu at the zone given. Once per end: a second call before the first has taken the player away (every sentinel's death script ends one flashback) does nothing |
| `addHero("cyclops")` | with `AddHero=1`, the hero joins the party on the spot, no reload (the game's own unused routine for it); 0 when off, so the script can fall back |
| `getPartyMember(0)` | slot 0's hero, `""` when empty |
| `addSkillPoints("_ACTIVATOR_", 1)` | 1 to 20 unspent skill points to the character the name means (an item's `onactivate` names the hero who took it as `_ACTIVATOR_`; `_ACTIVE_HERO_`, `_HERO1_`.. and `_ALL_HEROES_` work as in `setXP`): the game's own counter the skills screen spends from and the save keeps; nothing else changes. X-Men Legends I's free-skill-point pickup; the game has no call of its own for one |
| `addStatPoints("_ACTIVATOR_", 1)` | 1 to 20 unspent attribute points to the character the name resolves to, using the native saved counter. The player chooses which stat to raise. Invalid amounts or signed-counter overflow are refused; no XP or fixed stat is changed |
| `joinHero("cyclops")` | the hero joins the party without the team menu: the active hero's spot and the party are saved on the side-mission stack with the hero added to the saved party, and the zone reloads there with it (the game's own `restorelastzone`, which takes the record off again). 1 when the reload is on its way, 2 when the hero is in the party already, 0 when it can't (off, party full, stack full, another load waiting - the log says which), so the script can fall back. The script's next console command must wait for the reload: it is queued, and the game runs it at the next frame |

A script asks first, into a variable it declares, so the same script works with and without the fix:

```python
x1ft = iadd(0, 0 )
x1ft = xml2fixFeature("forcedteams" )
if x1ft == 1
     seatParty("magma", "", "", "" )
     setSkinset("civilian", "magma" )
     loadMapKeepTeam("mansion/man1a/mansion1a_1" )
else
     loadMapChooseTeam("mansion/man1a/mansion1a_1" )
endif
```

A fixed party stays fixed at the Xtraction Points too: with `ForcedTeams=1`, while the game flag `teamlock` bit 1 is set, their menus (`extractionPoint`, and `extractionPointLite` when it offers the team change) show **Change Team** greyed out, the way the online Game Type menu greys out Danger Room, so nobody can swap a hero in or out mid-mission - online neither a player on standby (more players than the party has heroes) nor a joiner whose hero opened the menu. The mod sets the flag at each forced mission's start and clears it at every other start (`setGameFlag("teamlock", 1, 1 )` / `setGameFlag("teamlock", 1, 0 )`); a game flag is saved with the game and sent to joiners with the host's save, so every machine shows the same menu. Xtract and Save Game stay.

The game drops a call to a function it doesn't know when the script compiles, and nothing else: without the fix, or without `ForcedTeams`, the `xml2fixFeature` line goes, `x1ft` stays 0 and the team menu opens as before. `ForcedTeams=0` keeps the functions but has them report off. Switching it off between a flashback's start and its end (a game saved inside a flashback, loaded with `ForcedTeams=0` or without the fix) leaves the saved party on the game's side-mission stack: the end opens the team menu, nothing takes the record off, and it stays in the saves until a New Game (zone loads meanwhile take the game's side-mission path, and the stack has one place left); with the fix and `ForcedTeams=0`, `xml2-fix.log` warns about it. The functions are registered by pointing the game's own registration at a longer copy of its function table, after every byte they rely on is checked against the retail build (on any other build nothing is added); every call and what it did goes to `xml2-fix.log`.

## ⚙️ Settings: xml2-fix.ini

`xml2-fix.ini` sits next to `dinput.dll`, in the game folder. It is optional: every key has a default, and no file means every default ([what's on by default](#whats-on-by-default)). The game's *Advanced options* rows and the Ultimate Legends launcher write the same file. Keys are read when the game starts.

**How it's read** (every key of every section; the launcher reads it the same way):

- A value ends at the first `;`, and the spaces around it don't count: `Domain=off   ; for now` is `off`. A `#` is part of the value.
- A key with nothing before its `;` (`Domain=   ; later`), or with nothing after its `=` (`ShowZone=`), is the same as no key at all: the default.
- Switches take `1`/`0`, `true`/`false`, `yes`/`no` or `on`/`off`, in any case; anything else is the key's default.
- A value the fix refuses (out of range, misspelt) is written to `xml2-fix.log` with the reason, and the default applies.

**[Display]** ([details](#%EF%B8%8F-display))

| Key | Default | Meaning |
| --- | ------- | ------- |
| `Mode` | *(the game's own)* | `fullscreen`, `borderless` or `windowed`; unset: the game's exclusive fullscreen, as it ships |
| `Width`, `Height` | `0` | force a resolution; `0`: the desktop's size (borderless) or the game's own setting |
| `Topmost` | `0` | borderless/windowed: `1` keeps the game above other windows |
| `RunInBackground` | `1` | borderless/windowed: `0` pauses the game while another window has the focus, like the stock game |
| `FrameRate` | *(the game's own 60 fps cap)* | `10` to `1000` fps, `refresh` (your desktop's rate) or `0` (unlimited, which can change per-frame motion). Menus stay at 60 or below. |
| `VSync` | *(the engine's own: off)* | `1` or `0`; in a window, `1` paces frames at the desktop's refresh rate |
| `HideHudMouseButtons` | `0` | `1` hides the PDA and X-Men mouse shortcuts after restarting. Esc/F1 and Start/Back still work. |
| `ResolutionList` | *(the game's own list)* | `all`: up to 64 sizes in *Options → Video*, in every mode; `game`: the game's 20, never overflowing |
| `InGameOptions` | `1` | `0` hides the four display rows in *Options → Controls → Advanced*. The active pad's Accept and Back buttons work either way. |

**[Input]** ([details](#button-prompts))

| Key | Default | Meaning |
| --- | ------- | ------- |
| `Prompts` | `auto` | `auto`: each player's prompts follow the device they last used; `pad`; `keyboard`; `off`: the game's own prompts |
| `PromptColors` | `1` | `0`: every pad button as plain `[A]`-style text |
| `CacheDeviceScan` | `1` (`0` under Wine/Proton) | background controller scans and XInput slot discovery; `0` restores the previous paths ([details](docs/controller-scan-cache.md)) |
| `LatePads` | `1` | binds controllers connected after startup and preserves absent-pad bindings in Advanced Options; `0` restores the behavior before this fix. Restart after changing it ([details](docs/controller-hotplug.md)) |
| `CutsceneMouse` | `1` | `0`: the game's own rule, where only a locked-controls cutscene stops the mouse (a mod's cinematic without `lockControls` lets it outline characters and click to move) |

**[Online]** ([details](#-online))

| Key | Default | Meaning |
| --- | ------- | ------- |
| `Domain` | `openspy.net` | GameSpy lookups go to the same host under this domain; `off`: no redirect |
| `Server` | *(none)* | an IPv4 address every GameSpy and OpenSpy host name resolves to (a self-hosted OpenSpy); wins over `Domain` |
| `LocalIP` | `auto` | `auto`: the address Windows reaches the internet from goes first; `first`: Windows' order, as without the fix; or one of this PC's addresses |
| `TickRate` | *(the game's own, 30)* | `60`: online sessions run at 60 frames a second like single-player (the game's speed is unchanged); `30`: the game's own rate, the fallback for a slow PC. Online it is gameplay-agreement rule 29, so every player needs the same value ([details](docs/online-tick-rate.md)) |
| `TickWait` | `timer` (with `TickRate`) | how an online frame waits for its turn: `timer` sleeps on a high-resolution timer (the game uses a fraction of a CPU and holds 60 on a busy PC); `spin` is the game's own busy-spin, as in 1.8.0-beta.3 ([details](docs/online-tick-rate.md#the-15-fps-cliff-tickwait)) |
| `GameVersion` | *(the game's own, `1.30`)* | 1 to 4 letters, digits, `.`, `-` or `_`; only players on the same version see each other's games (for mods that are another game, such as the X-Men Legends I port) |

**[Discord]** ([details](#-discord))

| Key | Default | Meaning |
| --- | ------- | ------- |
| `Enabled` | `1` | `0`: no presence at all |
| `ShowZone` | `1` | `0`: where you are stays private ("Playing") |
| `ShowParty` | `1` | `0`: your heroes stay private |
| `LargeImage` | *(the game's picture)* | `none`: no images; or another art asset's key |
| `SmallImage` | *(the mode's badge)* | `none`: no badges; or one asset's key for every badge |
| `Game` | *(detected)* | `xml1` or `xml2`, if the detection is wrong |
| `ClientId` | *(the game's own application)* | another Discord application's id |

**[Game]**: for mods with their own campaign and the X-Men Legends I port, which sets these itself. Leave them out for XML2 as it ships. ([details](#-mods-with-their-own-campaign))

| Key | Default | Meaning |
| --- | ------- | ------- |
| `NewGameTeam` | *(the game's own)* | New Game's party: up to four heroes, comma separated |
| `ResetUnlocks` | `1` | `0`: New Game unlocks no heroes (the mod's scripts unlock them) |
| `SaveFolder` | *(the game's own)* | saves, `settings.dat` and screenshots in `Documents\Activision\<SaveFolder>` |
| `WindowTitle` | *(the game's own)* | the name of the game's window, taskbar button and alt-tab entry |
| `NewGamePlus` | `1` | `0`: New Game never offers "use saved game statistics" |
| `ForcedTeams` | *(not registered)* | `1`: ten script functions seat the parties a mod's missions want (and the pickup point functions); `0`: the party functions report off |
| `AddHero` | `0` | with `ForcedTeams=1`: `addHero` seats a hero mid-level (experimental) |
| `JoinHero` | `1` | with `ForcedTeams=1`: `joinHero` adds a hero to the party with a reload on the spot; `0`: it reports off |
| `PostgameScript` | *(the game's own)* | after the end credits, run `Scripts\<name>.py` instead of loading XML2's last zone |
| `EndHeroUnlock` | `1` | `0`: the ending unlocks no hero and shows no popup |
| `MainMenuItems` | *(XML2's names)* | the main menu's item names for the mouse slots and Quit, comma separated |
| `ReviewStats` | `1` | `0`: the Review menu has no Stats tab |
| `PersonalItemPicture` | `stock` | `window` draws a personal item's picture as the first game's 256x128 window over the menu panels instead of fullscreen; the picture must be the first game's 512x256 art ([details](docs/personal-item-text.md)). |
| `PersonalItemText` | `1` | Personal-item pictures sit behind their descriptions; `0` retains the original image depth. Other menus and explicit menu `depth` values are unchanged ([details](docs/personal-item-text.md)). |
| `Xtract` | `1` | `0`: an Xtraction Point's menu has no "Xtract" world map choice |
| `XtractionShop` | `0` | `1`: let a companion builder append the first game's Xtraction services (Load, Danger Room, Healer, Forge) as each point permits through `extractionPointServices` ([details](docs/xtraction-shop.md)) |
| `RevivalCost` | (none) | `xml1`: a fallen hero costs the first game's 200 x G^2, G = min(5, the roster's highest level / 10 + 1) - 200 / 800 / 1,800 / 3,200 / 5,000 Tech Bits - instead of max(200, 2 x level^2); rule 10 revision 3 since 1.8.0 (the 200 x level^2 of 1.5.0 to 1.8.0-beta.7 is refused) ([details](docs/xtraction-shop.md#revival-price)) |
| `DangerRoomGate` | (none) | a main-menu item name (the port: `button3`): disabled until Phoenix has been in a campaign on this profile, the first game's Danger Room gate ([details](docs/xtraction-shop.md#main-menu-danger-room-gate)) |
| `XPCurve` | `xml2` | `xml1`: X-Men Legends I's level table (cap 45) and kill XP |
| `StatHelp` | `1` | the stats screen's Body and Strike help texts state the applied `[Balance]` numbers instead of the engine's retail ones; `0` keeps the game's own texts (details: the `[Balance]` paragraph above and [docs/stat-help.md](docs/stat-help.md)) |
| `BreakRule` | `xml2` | `xml1`: an object whose definition carries `xml1structure` breaks only to an attack of that level on X-Men Legends I's scale ([details](docs/break-rule.md)) |
| `PlacementCrush` | `xml2` | `xml1`: while an object is settled on the floor (at a zone's load, or 0.5 s after a spawn in play) it no longer crushes another, so furniture authored overlapping makes no hits on entry ([details](docs/placement-crush.md)) |
| `DoubleHeal` | `1` | `0`: a health or energy pack always heals its single amount and plays the pack's own sound, as in X-Men Legends I (XMen2.exe sometimes doubles it and plays a darker "double" sound; see `src/double_heal_rules.hpp`); the stats screen's Body and Focus helps drop their double-chance lines |
| `ComboPopupGuard` | `1` | `0`: the game's own team-combo popup, which crashes (XMen2.exe+0x1a6848) when one of the two heroes' heads could not be made because the game's model pools were full; with `1` such a popup is hidden as its own timeout hides it, the combo's XP and count unchanged (see `src/combo_heads_rules.hpp`) |
| `CharacterLadderPaths` | `0` | `1`: characters follow the descent paths a mod gives their ladder animations ([details](docs/character-ladder-paths.md)) |
| `AutoAdvance` | `1` | a conversation line with a negative `timeDelay` goes on by itself once its voice has played; `0`: every line waits for accept |
| `ReplyVoices` | `1` | a chosen reply's voice plays out before its answer; `0`: cut one frame in, as the game has it |
| `ReplyCursor` | `1` | a reply menu come back to keeps a reply highlighted; `0`: the game's clamp |
| `ConfirmationRelease` | `0` | `1`: a physical accept binding answers one popup until released, including a popup that immediately replaces it ([details](docs/confirmation-release.md)) |
| `ObjectiveDescriptions` | `0` | `1`: mission `updatedescription` appears in the journal while the objective is complete ([details](docs/objective-descriptions.md)) |
| `GeometrySharingBlendIndices` | `0` | `1`: skinned models share geometry only when their packed blend indices match too ([details](#geometry-sharing)) |
| `ExplosiveFirstHit` | `0` | `1`: an explosion is a new attack for the victim its projectile already hit, as in X-Men Legends I ([details](docs/explosive-first-hit.md)) |
| `RankCosts` | `0` | `1`: a talent rank costs the `cost` of its `<level>` (1 without one) when it is bought, refunded, auto-spent, respecced or lost with a level, and the skills screen offers it only when the hero can pay, as in X-Men Legends I ([details](docs/rank-costs.md)) |
| `LevelSkillPoints` | (none) | `xml1`: a level divisible by 5 gives (and a level lost takes back) 2 skill points, any other 1, as in X-Men Legends I ([details](docs/rank-costs.md#skill-points-per-level-gamelevelskillpointsxml1)) |
| `LevelStatPoints` | (none) | `xml1`: a level divisible by 5 gives (and a level lost takes back) 8 stat points, any other 4: X-Men Legends I's 2 / 1 for heroes whose stats are its x 4 ([details](docs/rank-costs.md)) |
| `NpcPowerRule` | `xml2` | `xml1`: enemies pay energy for powers, decide every 2 s with at least half energy, use the first game's combos and visibility rules and a hit reaction spends the enemy's combo step and attack decision as in the original, the brain runs through locked attacks and powers as in the original and power attacks are never blocked (gameplay rule 16 revision 11 from 1.8.0-beta.7, revision 10 in beta.6, revision 4 before; [details](docs/npc-power-rule.md)). Whether hero stun time now matches the original has not been measured since `StunRule` revision 3 (Legends Classic issue #101, open). |
| `NpcSemiAuto` | off | `xml1` with `[NpcSemiAuto] Count` and `W1..Wn` rows (actor, recoil, range, burst, leader, warm-up, flags, trace time, accuracy; pipe-separated, binary32 hex; schema 4 since 1.8.0-beta.7): X-Men Legends I's weapon brain for those NPCs - one shot per recoil period, no bursts or melee at range, the grenade held at full energy, bullet hits gated by the weapon's trace time (1.8.0-beta.6; trace time 1.8.0-beta.7; needs `NpcPowerRule = xml1`; adds the weapon brain to gameplay rule 16 revision 10's record; [details](docs/npc-semi-auto.md)) |
| `ObjectWorldImpact` | `xml2` | `xml1`: zero ordinary landing damage against non-physical targets, as in XML1 (gameplay rule 17 revision 1; [details](docs/object-world-impact.md)). |
| `BoxHarmOrigin` | `xml2` | `xml1`: original boxed-harm zero dispatch origin, correcting the PC centre-based upward-fire impulse. Builder default on; requested-only gameplay rule 21, revision 1 ([evidence and limits](docs/box-harm-origin.md)). |
| `HarmLoopStartup` | `xml2` | Opt-in `xml1`: keep the authored creation-relative first activation and ordinary start-on loop. Requires matching builder output; developer option, online blocked when requested; no gameplay rule ([details](docs/harm-loop-startup.md)). |
| `HarmSingleChain` | `off` | `single`: retain one pending repeat chain for ordinary boxed touch fires (about one hit per 0.4 s). Explicit scheduling policy, not proven XBE parity. Builder default on; requested-only gameplay rule 23, revision 1 ([details](docs/harm-single-chain.md)). |
| `StunRule` | `xml2` | `xml1`: original party stun playback and input recovery; rejected/interrupted stuns do not resume after get-up; every stun hit on a party hero requests the stun, as in the original. Enemy stuns stay native (gameplay rule 18 revision 3; [details](docs/stun-rule.md)). |
| `SkatingRule`, `TeleportLandingRule`, `PopupRule`, `PopupLandRule`, `ChargeRule`, `NightcrawlerRule`, `GambitRule` | `xml2` | Independently opt into `xml1` shared-handler traversal, landing, popup, charge lifecycle and target/object eligibility. For XML1 content profiles; requested-only gameplay rule 42 revision 1 carries the selected mask ([keys, byte sites, tests and live checks](docs/shared-handler-rules.md)). |
| `LiftRule` | `xml2` | `xml1`: an object the Legends Classic builder marked with `xml1heaviness` (the first game's heaviness 4 and 5, which XMen2.exe folds into its unliftable class 3) is lifted by X-Men Legends I's rule - Might rank 3 lifts heaviness 4, nobody lifts 5 - with XML1's throw impact levels and carried damage; every other object keeps the game's rule. Requested-only gameplay rule 38, revision 2 ([details](docs/lift-rule.md)). |
| `Xml1WallCling` | `xml2` | `xml1`: the acrobat moveset's wall cling and back-flip (`ch_clingwalldecide` / `ch_clingwallbackflip`, acrobatics 2) get X-Men Legends I's handlers; XML2 carried the moves with none. Requested-only gameplay rule 39 ([details](docs/xml1-cling.md)). |
| `Xml1RogueDecide` | `xml2` | `xml1`: Rogue's power decision `ch_roguedecide` (drain a victim in front of her, else `drain_notarget`), with the matching Legends Classic heroes output only. Requested-only gameplay rule 43 ([details](docs/xml1-rogue-decide.md)). |
| `Xml1GrabCarry` | `xml2` | `xml1`: X-Men Legends I's grab lifecycle (1.9.0-beta.1): Juggernaut's grab-and-hit (`ch_grab_attack`), the shared grab victim, pickup and thrown-landing recovery, the ally throw and the flying charge picking up the character it hits. Revision 3 adds the flying carry and XML1's flight upkeep; `[Game] Xml1FlyingCarry = 0` (what the beta 8 builder writes) keeps the rule without the flying carry. Requested-only gameplay rule 45 revision 3, values `{1,15,0,0}`, or `{1,23,0,0}` without the carry ([details](docs/xml1-grab-carry.md)). |
| `JumpAttackDamageRule`, `FlyChargeDamageRule`, `ColossusChargeRule`, `BeastBounceRule`, `FastballRule`, `IdleBoredRule`, `LocomotionScaleRule`, `AnimationPhaseRule`, `TeleportVisibilityRule`, `TelekinesisRule`, `GuardDecideRule` | `xml2` | Independently opt into `xml1` (1.9.0-beta.1): the jump attack's and flying charge's damage from `values.xmlb`'s L3 row, Colossus's charge, Beast's bounce, the fastball contact, the idle/bored choice, the animation rate's scale and phase and Nightcrawler's teleport visibility as in X-Men Legends I. Phoenix telekinesis and guard interaction policy additionally require installed rule 45 and are in progress (the beta 8 builder does not write them; [contracts and live checks](docs/tk-guard.md)). One requested-only gameplay rule 46 mask `{installed_mask,0,0,0}` ([details](docs/shared-handler-c-rules.md)). |
| `Xml1Bosses` | *(none)* | A comma list of X-Men Legends I boss brains XMen2.exe lacks (`dopples`, `avalanche`, `pyro`, `mystique`, `shadowking`, `marrow`, `magneto`, `blob`), run by one shared dispatcher beside Master Mold; the builder lists only the bosses a build carries. Gameplay rule 40 ([details](docs/xml1-controllers.md)). |
| `PackAmount` | `xml2` | `xml1`: a health or energy pack restores a quarter of the maximum, as in X-Men Legends I, instead of a third ([details](docs/pack-amount.md)) |
| `DeathRule` | `xml2` | `xml1`: an entity dies on the hit that leaves it below 1 health, as in X-Men Legends I, instead of only at 0 ([details](docs/death-threshold.md)) |
| `Xml1Multipart` | `0` | `1`: X-Men Legends I's breakable parts (a stats `<Multipart>` row's health, break, effects and the attacks it carries: Juggernaut's helmet, the Sentinels' arms) ([details](docs/multipart.md)) |
| `X1Leader` | `0` | `1`: the stats entries a mod lists in `Data\x1leader.txt` are X-Men Legends I leaders: heroes don't flinch from their projectiles, and they drop as the first game's leaders do (four drops, a health / energy / Xtreme pick) |
| `SoloMode` | `0` | `1`: X-Men Legends I's solo mode: `setSoloMode(actor, on)` keeps the rest of the party behind (a mod's solo boxes and bridges), and they regroup as in the first game ([details](docs/solo-mode.md)) |
| `DeathSwitchClear` | `0` | `1`: when the controlled hero dies, the hero given its controller stops the walk its AI had started instead of finishing it with no input, as in X-Men Legends I ([details](docs/death-switch.md)) |
| `ClassicMainBackdrop` | `0` | `1`: the classic main menu's Cerebro room is drawn with its original bright textures ([details](#classic-main-menu-backdrop)) |
| `ClassicMainPanelBounds` | `0` | `1`: the classic main menu's buttons answer the mouse over their whole visible panels ([details](#classic-main-menu-backdrop)) |
| `LegendsClassicFonts` | `0` | `1`: enable the online menus' four private font slots, per-style glyph scale and device-following prompt glyphs; requires the builder's complete private font assets ([details](docs/scoped-online-fonts.md)) |
| `ClassicHud` | off | `xml1`: the HUD drawn from a Legends Classic build's classic atlas and models (1.8.0-beta.5; the small map stays XML2's own, unframed; display only; refuses without the build's assets) ([details](docs/classic-hud-pilot.md)) |
| `ClassicCodex` | `0` | `1`: the Codex's Details opens the list entry under the cursor and Back from a biography returns to the list (1.8.0-beta.5; display only) |
| `ClassicObjectives` | `0` | `1`: the pause menu's Objectives page lists only visible objectives (no hole for a hidden one) and opens on the current one, as the first game's list does (1.9.0-beta.1; display only, docs/classic-objectives.md) |
| `ClassicSpeakers` | `0` | `1`: a conversation line the mod marks `speakerLabel="<name>"` shows that name beside the line while its `%TOKEN%` keeps the portrait and talk animation - X-Men Legends I's "Alison" on Magma's lines (1.8.0-beta.7; display only) |
| `DangerRoomPrizes` | `1` | Hide empty award/prize rows in course results and Overview; real prizes and grants stay native. `0`: original presentation ([details](docs/danger-room-prizes.md)). |
| `DangerRoomParty` | `xml2` | `xml1`: original Cyclops/Phoenix/Storm/Wolverine fallback for an incomplete non-solo course party (requested-only rule 19 revision 1). |
| `DangerRoomHealthBars` | `xml2` | `xml1`: show the target health gauge for protected Danger Room training opponents. Builder default on; requested-only gameplay rule 22, revision 1. Protection and course limits remain; native dirty-stat refresh/clamp timing parity is unproved. Required combo hits kill training targets through the native [course death/progress path](docs/danger-room-courses.md). |
| `ResistanceDisplay` | `xml2` | `xml1`: original colored resistance subtitles under a targeted enemy's health gauge, using active scoped modifiers. Display only; no gameplay rule ([details](docs/resistance-display.md)). |
| `OnlineConversations` | `stock` | `lockstep`: automatic conversation lines advance at the same game time on every PC, preventing voice-end timing from dropping co-op. Online selected replies no longer play their full voice; single-player is unchanged. Both peers need XML2 Fix 1.7.0 and matching settings (rule 27 revision 1); Legends Classic 0.2.4 enables it after a rebuild ([agreement](docs/gameplay-agreement.md)). |
| `FastTransfer` ([Online]) | `0` | `1` (with `[Limits] EntityCapacity=1`): send a saved campaign to co-op peers as data/zero-run records with a pool-bounded 32-message window - seconds instead of minutes. Builder default on. Every PC must use it (gameplay rule 24, revision 1, requested-only). |
| `ReceiveValidation` ([Online]) | `1` | `1`: the game checks every network message it receives (size and shape, per message type) before its handler runs and drops one that doesn't fit, with a rate-limited line in `xml2-fix.log`; nothing changes on the wire, so it works with peers that don't have it. `0` runs the game's own unguarded handlers. |
| `Xml1LockOnEffects` | unset | Builder-provided `beam,surface,target` effect paths restore first-game lock-on visuals; targeting stays native ([details](docs/lockon-effects.md)) |
| `Xml1LockOnAim` | `0` | `1`: use the animated head for lock-on, as in XML1. Requires valid `Xml1LockOnEffects`. Requested-only gameplay rule 20 revision 1; failed requests refuse online admission ([details](docs/lockon-effects.md)) |
| `Xml1MasterMold` | `0` | `1`: X-Men Legends I's Master Mold fight; needs `Xml1MoldStage` ([details](docs/xml1-controllers.md)) |
| `Xml1MoldStage` | *(none)* | the saved flag holding that fight's stage, as `flag:first_bit:width`; written by the port's builder |
| `Xml1Turrets` | `0` | `1`: X-Men Legends I's scan turrets scan, track and fire, from the mod's `[Xml1Turrets]` section (`Count`, `T1`..`T32`, one placement each; written by the port's builder) ([details](docs/xml1-controllers.md)) |

**[Balance]**: X-Men Legends I's combat numbers, for the port, which sets these itself ([details](docs/balance.md)). Every key is on its own; leave them out for XML2 as it ships.

| Key | Default | Meaning |
| --- | ------- | ------- |
| `EnemyHealthPerBody` | *(the game's own, 3)* | `1` to `50`: health per body point of every character whose stats the mod didn't scale |
| `HeroHealthPerBody` | *(the game's own, 3)* | `1` to `50`: the same for the scaled heroes (tuning) |
| `HeroStatScale` | `1` | `1` to `8`: what the mod multiplied its heroes' stats by; the keys below divide by it for scaled heroes |
| `NativeStatHeroes` | *(none)* | herostat entries the mod didn't scale, comma separated |
| `StrengthBonus` | *(the game's own, 0.05)* | `0` to `1`: a hit's bonus per strength point |
| `MindBonus` | *(the game's own, 0.01)* | `0` to `1`: a mental hit's bonus per mind point (the stats screen shows it) |
| `HeroStrengthBonus`, `HeroMindBonus` | *(StrengthBonus / MindBonus over HeroStatScale)* | `0` to `1`: the scaled heroes' bonus per stored point (tuning) |
| `MightBonus` | *(the game's own, none)* | `0` to `0.5`: every hit x (1 + this x the attacker's rank of `might`), ranks above 3 as 3 |
| `PowerAttacks` | `xml2` | `xml1`: `DamageScale="x1power"` reads as `none` (no stat bonus, never a miss), as XML1's power attacks |
| `HitChance` | `xml2` | `xml1`: XML1's melee hit chance, (30 + attacker's speed and level - defender's) x 2.5 %, at least 10 % |
| `HitChanceBase`, `HitChancePerPoint` | `30`, `0.025` | with `HitChance=xml1`: the formula's two numbers (`0` to `60`; `0.001` to `0.1`) (tuning) |
| `Rounding` | `xml2` | `xml1`: a hit's stat and affecter bonuses worked out on the whole-number roll and rounded down, as XML1's |
| `DamageRolls` | `xml2` | `xml1`: an attack's damage is rolled as a whole number in its range, as XML1's (powers and punches) |
| `ReceiveRounding` | `xml2` | `xml1`: the receive side turns a hit into a whole number after the defense and after the scale, as X-Men Legends I does (10 against 0.5 defense and 0.5 scale is 4, not 4.75). Gameplay rule 41 ([details](docs/balance.md)). |
| `DamageCap` | `xml2` | `xml1`: a hit is capped at X-Men Legends I's 32,000 instead of 1,000,000. Gameplay rule 41 with `ReceiveRounding`. |
| `MeleeWeapons` | *(none)* | `name:type:bonus:damage-bits` records separated by `\|`: the fixed bonus a stats entry's melee weapon adds, written by a mod from its weapon data ([details](docs/balance.md#melee-weapons-and-integer-damage-draws)) |

**[Save]** ([details](docs/save-format.md))

| Key | Default | Meaning |
| --- | ------- | ------- |
| `Format` | `xml2` | `lc`: saves as `.lcsave` files in `SaveLC` with permanent identities, the old saves converted once; `off` / `xml2` / no key: the game's own files, untouched |

**[Limits]** ([details](#bigger-zones))

| Key | Default | Meaning |
| --- | ------- | ------- |
| `ActorSlots` | *(the game's own, 40)* | `41` to `127` slots for loaded characters' skins and animations |
| `ResourceNames` | *(the game's own, 450; `1024` with `ActorSlots`)* | `451` to `4096` resource names |
| `ItemEnhancements` | *(the game's own, 375)* | `376` to `1024` item enhancement records (`Data/items` stops loading past the pool) |
| `FightStyles` | *(the game's own, 19)* | `20` to `32` distinct fighting/power styles and movesets |
| `EffectCurves` | *(the game's own, 900)* | `901` to `16384` animation curves of loaded effects (past the pool, effects lose their particles) |
| `AttachedPowerups` | *(the game's own, 128)* | `256` attached powerups; only 256 ([details](docs/power-pools.md)) |
| `VFNodes` | *(the game's own, 192)* | `256` virtual-function nodes; only 256 ([details](docs/power-pools.md)) |
| `MoveTriggers` | *(the game's own, 19)* | `20` to `127` triggers per move (sounds, flashes and other events of a long attack) |
| `EntityCapacity` | `0` | `1`: 32 actor / 768 generic / 1024 World entity handles instead of 32 / 224 / 256; needs `[Save] Format=lc` ([details](docs/entity-capacity.md)) |
| `ScriptFunctions` | *(1024 with `[Game] ForcedTeams`, otherwise the game's own, 320)* | `321` to `4096` script function names; `320` keeps the game's own limit ([details](docs/script-functions.md)) |
| `IGBCache` | *(the game's own, 200)* | `201` to `2048` IGB (model file) cache records; `ResourceNames` comes along (2048 by default); online it is gameplay-agreement rule 31 ([details](docs/igb-cache.md)) |

**[Engine]** ([details](docs/model-pools.md))

| Key | Default | Meaning |
| --- | ------- | ------- |
| `ModelPools` | `off` | `x4`: the model component pools four times the game's (handles and transforms 4096, IGB 2048, shader effects 2048, actors 128, particle clouds 128 ...), `x2`: half that; online it is gameplay-agreement rule 28, so every player needs the same value ([details](docs/model-pools.md#co-op)) |
| `ModelHandles` | *(the profile's)* | with `x2` / `x4`: model handles and their transforms from the profile's count up to `16384` (`8192` for `[Limits] IGBCache=1024`); part of rule 28's values |

**[TestMode]**: optional player testing tools ([details](#player-testing-mode)); either switch disables online play until both are off and the game is restarted.

| Key | Default | Meaning |
| --- | ------- | ------- |
| `ForgeEverywhere` | `0` | Offer Forge at every Xtraction Point, without changing campaign unlocks |
| `Hotkeys` | `0` | Enable the three testing hotkeys during normal play |
| `KillEnemiesKey` | `F8` | Defeat ordinary enemies; preserve protected/scripted actors |
| `InvulnerabilityKey` | `F9` | Toggle party invulnerability for the current game session |
| `ReturnToStartKey` | `F10` | Return the living party to the nearest player start with verified floor and headroom |

**[Test]**: for automated testing ([details](#-driving-the-game-from-a-script))

| Key | Default | Meaning |
| --- | ------- | ------- |
| `InputPipe` | `0` | `1`: a named pipe through which a script presses keys and pad buttons, runs script statements and saves screenshots |
| `PipeName` | `xml2-fix-input` | the pipe's name: letters, digits, `-` and `_`, up to 64 |
| `VirtualPads` | `0` | `1` to `4`: pads the game sees with nothing plugged in, in place of real controllers |
| `ScriptFunctionProbes` | `0` | `1` to `64`: test functions `xml2fixProbe1`..`N` registered behind the fix's own, each call logged ([details](docs/script-functions.md)) |
| `SoloTrace` | `0` | `1`: the log names each automatic solo-mode regroup check and the peers it reached ([details](docs/solo-mode.md)) |
| `MultipartTrace` | `0` | `1`: the log names every breakable-part owner spawned, every part hit (damage, current part, its health, the break roll) and every refused attack ([details](docs/multipart.md)) |
| `TurretTrace` | `0` | `1`: the log follows each scan turret: its target search, aim, shots and hits ([details](docs/xml1-controllers.md)) |
| `MoldTrace` | `0` | `1`: the log follows the Master Mold controller's phase and step once a second ([details](docs/xml1-controllers.md)) |
| `MoveTriggerTrace` | `0` | `1`: the log follows the raised move-trigger arena: handles, epochs, occupancy ([details](docs/move-triggers.md)) |

**[Debug]**

| Key | Default | Meaning |
| --- | ------- | ------- |
| `HookSingleThunkImports` | `1` | Supports executables whose rewritten import tables no longer include import names. Use `0` to restore name-table-only lookup after restart. On those executables this may disable controller, mod and network hooks or prevent Legends Classic from starting. |
| `LogNetwork` | `0` | `1`: `xml2-fix.log` lists every connection and query the game makes |
| `LogFiles` | `0` | `1`: `xml2-fix.log` lists every file the game opens |
| `LoadLibraryTrace` | `0` | `1`: `xml2-fix.log` lists every DLL the game and its engine libraries load (requested name, result or error, calling module) and the engine's plugin-folder searches, for a start-up "Library ... could not be loaded" report |
| `LogBreakRule` | `0` | `1` (with `BreakRule=xml1`): `xml2-fix.log` lists every melee level worked out and every hit on an object, with the verdict |
| `SaveDumpRefused` | `0` | `1` (with `[Save] Format=lc`): a refused campaign save also writes the game's own save image to `SaveLC\refused-native-<time>.save`, for a bug report ([details](docs/save-format.md)) |
| `SaveTrace` | `0` | `1` (with `[Save] Format=lc`): the log counts the game's own save capture and every per-object restore, for a bug report ([details](docs/save-guards.md)) |
| `SaveTiming` | `0` | `1` (with `[Save] Format=lc`): the log times each save's capture, digest and write ([details](docs/save-format.md)) |

## 🔒 Privacy

- **The fix makes no network connections of its own:** no telemetry, no update check, no account.
- **Discord** (on by default): the presence goes to the Discord app on your own PC through its local pipe, and Discord shows it to whoever it shows your activity to. It holds the zone, your heroes and their levels, the mode and the number of players online; no player names, no PC, network or account details. `[Discord] Enabled=0` switches it off; `ShowZone=0` and `ShowParty=0` share less. [Details](#-discord).
- **Online** (on by default, used only from the game's *Play Online* menu on): the game's GameSpy traffic goes to OpenSpy, an independent service ([what it sees](#-online)). `[Online] Domain=off` switches the redirect off.
- **`xml2-fix.log`** stays on your PC. It can hold this PC's name and local network addresses (once you open *Play Online*) and folder paths: look it over before posting it publicly.
- **The test pipe** (`[Test] InputPipe`, off by default): while it is on, any program running as you on this PC can press keys in the game and save screenshots through it.

## 🔍 What was actually wrong

- **No gamepad defaults.** The PC build's built-in bindings table has keyboard keys for player 1 and nothing at all for gamepads, for any player. Even a controller the game knows by name starts unbound.
- **Modern pads look odd to it.** The game reads pads through DirectInput. An Xbox Wireless Controller over Bluetooth, for example, reports both triggers on one shared axis and a different axis set to what 2005-era pads had, so even hand-made bindings behave oddly.
- **GameSpy is gone,** and with it the servers the game looks up by name.
- **Fullscreen only.** The game hard-codes exclusive fullscreen and builds its resolution list from the Direct3D 8 mode list into 20 fixed slots with no bounds check - a modern adapter offers more sizes than that, and the rest overwrite the default key bindings stored right after the table; the engine's own windowed path is never used on PC.
- **60 fps, burning a core.** The game's frame function rewrites its minimum frame time to 1/60 s every frame (so the engine's `max_fps` setting can never matter) and busy-waits until it has passed. Fullscreen presents never wait for the vertical blank either. Its options panel has no row for any of this, and two hundred empty pixels where one could be.
- **Keyboard prompts for everyone.** The label behind every on-screen prompt shows a player's first bound key in a fixed order in which the keyboard comes before the pad, and inside menus a fixed menu key first of all, which is why the skills screen's power wheel offers *[Esc]* for Smash.
- **No room for bigger zones.** The table for loaded characters' skins and animations has 40 slots, the table of loaded resource names 450, and both fail silently when full: the crash comes later, somewhere else.
- **No place for mods.** The game only reads its own folder, so mods overwrite its files.

## 🛠️ How the fix works

`dinput.dll` sits in the game folder, where Windows loads it in place of its own copy. It forwards everything to the real DirectInput and:

1. **Presents every Xbox-compatible pad as a Logitech Dual Action** (`046D:C216`), a classic pad from the game's era with digital triggers and the right stick on Z / Rz. It builds that pad's DirectInput state from XInput, in the Dual Action's exact layout (buttons, hat, both sticks, respecting the game's own axis ranges). The game reads pads through two separate DirectInput versions, and both see the same pad. XInput itself is loaded on a thread of the fix's own as the game starts: its first call finds the controllers through Windows' device broker and can take seconds, which on the game's thread froze the start-up long enough for Windows to call the game "not responding". Until it has answered, the pad reads as idle (the logos and the first menu don't wait for it).
2. **Adds the layout above to the game's bindings.** It patches it into the game's built-in defaults in memory, so first runs and *Revert to defaults* include it, and adds it once to settings you already have.
3. **Redirects GameSpy host lookups to OpenSpy,** through the game's `gethostbyname`. The same hook answers the game's lookup of the PC's own name (how it picks its LocalIP, and the local addresses its GameSpy code reports) with the default route's address first ([Online](#-online)).
4. **Runs the game in a window when asked to** ([Display](#%EF%B8%8F-display)). The engine (Alchemy) creates its Direct3D 8 device fullscreen at the registry resolution; the fix hooks `IDirect3D8::CreateDevice` and `IDirect3DDevice8::Reset` to make the device windowed, places the engine's window itself (its `CreateWindowExA`, `SetWindowLongA`, `SetWindowPos` and `MoveWindow` calls), answers the game's read of its resolution setting with the desktop size so the HUD and aspect ratio match, and completes the Direct3D mode list the Video options are built from.
5. **Paces frames when asked to** ([Display](#%EF%B8%8F-display)). With `FrameRate` set, the 1/60 s constant the game's frame function writes is patched to 0 (after checking the bytes are the retail build's), which ends its busy-wait at once, and frames are paced in the fix's `IDirect3DDevice8::Present` hook with a high-resolution waitable timer and a short spin. Each frame the hook also reads the fields behind the game's own check for a menu, popup or conversation on screen (the menu manager's, the popup manager's and the conversation system's, the bytes of all three checked first) and paces at 60 while one is up. `VSync` is set in the same `CreateDevice`/`Reset` rewrite as the window mode.
6. **Puts those settings in the game's own options panel.** *Advanced Options* is hand-drawn Direct3D UI (Beenox's `BXIG` widgets), not a menu file, so the fix builds its rows with the game's own option-cycler class, exactly as the game builds its *FSAA* row, from a function it puts in place of the panel builder's final call; three more call-site replacements in the panel's close function persist Accept, Cancel and Revert. The engine draws, animates and navigates the rows; the fix only answers their callbacks. Every call site's bytes are checked first, so on any other build the panel is left as it is.
7. **Gives the resolution list room when asked to** (`ResolutionList=all`). The game `sprintf`s its list into 20 twelve-byte slots in its data and reads them back through the count next to them, so the seven instructions that carry the table's address (the writer, the slider, Accept, the builder's and the revert's index searches, the close function's two reads) get the address of a 64-slot table in the DLL instead, again after a byte check of each, and only once the engine's Direct3D is hooked. The list itself comes from the fix's `IDirect3D8::GetAdapterModeCount`/`EnumAdapterModes` hooks and never exceeds the table in use.
8. **Adds script functions for a mod's campaign when asked to** ([Mods](#-mods-with-their-own-campaign)). The game registers its 289 script functions once at start-up, by pushing its table and its count and handing them to its script system; before any of the game's code runs, the fix points those two pushes at a copy of the table with its nine functions after the game's own. They do what the game's own code does for its party changes (the party slot setter, the side-mission stack's `pushsidemission`, `restorelastzone` and `cancelsidemission`, a hero's costume byte), calling the game's functions.
9. **Names the pad's buttons in prompts.** Every prompt goes through one function that turns an action into its label; the game asks it for the first bound of a player's binding slots in a fixed order in which the keyboard always comes before the pad. The fix replaces that one call with its own, which reads the same bindings but picks the pad's for a player on a pad, and names it after the pad layout above. It learns who uses what from the input state the game has just read each frame (keyboard, mouse buttons, pads), and colours the face buttons through the one instruction that gives a single-character label its colour. Every byte involved is checked first; on any other build the prompts are left as they are.
10. **Tells Discord what you're playing** ([Discord](#-discord)). A thread of the fix's own reads the game's state once a second (every read guarded, so a zone load in progress can't hurt the game) and talks to the Discord app through its local RPC pipe, `\\.\pipe\discord-ipc-0` to `9`, as Discord's SDKs do, without them. `ExitProcess` is hooked where the game calls it - `msvcr71.dll`'s import, which `exit()` uses when the game quits normally, and the game's own, its C runtime's abort path - so quitting clears the presence first.
11. **Serves mods' files** ([Mods](#-mods)). The game's file lookups for reading go through the fix, which answers them from `mods\` in load order before the game's own folder.
12. **Raises two engine limits when asked to** ([Bigger zones](#bigger-zones)). The actor table moves into a bigger block in the DLL and the resource name table is rebuilt larger, both with the game's own constructors, before the game's start-up first asks for them.

```mermaid
flowchart LR
    pad["🎮 Your Xbox pad"] -- XInput --> fix["dinput.dll<br/><b>XML2 Fix</b>"]
    game["XMen2.exe"] -- "Which controller is this?<br/>What's pressed?" --> fix
    fix -- "A Logitech Dual Action (046D:C216)<br/>in its exact input layout" --> game
    fix -. "everything else, unchanged" .-> di["Windows DirectInput"]
    game -- "xmenlegpc.master.gamespy.com?" --> fix
    fix -- "xmenlegpc.master.openspy.net" --> dns["🌐 OpenSpy"]
```

It doesn't touch the game's files or saves, and it doesn't need an installer.

## 🧰 Troubleshooting

- **Rebound your pad and the prompts no longer match?** A known open issue ([#8](https://github.com/ChronoRixun/xml2-fix/issues/8)): the prompts follow the fix's layout, not custom bindings. It has not been reproduced yet, so reports are welcome.
- **Nothing changed?** Make sure `dinput.dll` is in the same folder as `XMen2.exe`, not a subfolder.
- **Bindings still empty?** The fix only adds its layout to players with no gamepad bindings at all. If you had already bound a pad for a player, that player keeps your setup. Use *Revert to defaults* in *Advanced options* to get the fix's layout.
- **Every launch writes `xml2-fix.log`** next to the DLL. It lists what the game saw and what the fix did. Attach it to any bug report (it can hold this PC's name, local addresses and folder paths: see [Privacy](#-privacy)).
- **Using Steam Input** (for a non-Steam shortcut) and buttons are off? Turn it off for the game, so the game sees your pad directly.
- **A setting has no effect?** Check the section name and the key's spelling against [Settings](#%EF%B8%8F-settings-xml2-fixini); `xml2-fix.log` says when it refuses a value, and why.
- **A mod's file isn't used?** `xml2-fix.log` lists every file a mod replaces (`mods: ... -> ...`). If yours isn't there, add `LogFiles=1` under `[Debug]` in `xml2-fix.ini`: the log then lists every other file the game opens, with the path it asks for. Check the mod's folder layout matches that path and its line in `mods\load-order.txt` starts with `+`.

## 🏗️ Building from source

Requires Visual Studio 2022 or later with the C++ workload (which includes CMake).

```powershell
cmake -S . -B build -A Win32
cmake --build build --config Release
build\bin\Release\xml2_test.exe          # add --live to watch your pad as the game sees it
```

That builds the fix without online rooms and drop-in (they need GameNetworkingSockets). The release build links it in:
[docs/BUILDING.md](docs/BUILDING.md) shows how to build the pinned libraries with `scripts/build-gns.ps1` (once) and point
the first command at them with `-DXML2_FIX_GNS_ROOT`, keeping the package under the checkout (or passing
`-DXML2_FIX_TRIM_PREFIX`) so that no local build path ends up in `dinput.dll`.

The output is `build\bin\Release\dinput.dll`. `xml2_test.exe` loads it the way the game does, then reads a connected controller through both of the game's DirectInput paths and checks the OpenSpy redirect; with no controller connected it still checks both paths on two virtual pads, driven through the test pipe. Release builds are produced by [GitHub Actions](.github/workflows/build.yml) from tagged source.

Also by the same author: [MUA Controller Fix](https://github.com/ChronoRixun/mua-controller-fix), for Marvel: Ultimate Alliance 1 & 2 (2016 PC).

## 📜 License, credits & disclaimer

[MIT](LICENSE). Use it, share it, build on it.

**Credits.** [OpenSpy](https://openspy.net) runs the community replacements for GameSpy's services that the online redirect points at. The banner and the Discord pictures are the project's own art, under the same licence (fonts: Anton and Barlow Semi Condensed, SIL Open Font License).

**Not affiliated, trademarks, your own copy.** XML2 Fix is an unofficial, non-commercial fan fix. It is not affiliated with, endorsed, sponsored or approved by Activision, Marvel, Disney, Raven Software, Beenox, Microsoft, Logitech, Discord or OpenSpy. Marvel, X-Men, X-Men Legends and all related character names are trademarks of Marvel. Activision is a trademark of Activision Publishing, Inc. Xbox is a trademark of the Microsoft group of companies. Discord is a trademark of Discord Inc. All other trademarks belong to their respective owners; the names are used only to say which game this fix works with.

It contains no game files or game code and doesn't change any file of the game: you need your own copy of *X-Men Legends II* for PC. Please don't post or link game files in issues or pull requests. Rights holders with a concern: please [open an issue](https://github.com/ChronoRixun/xml2-fix/issues) and it will be answered promptly and in good faith.

The software is provided "as is", without warranty of any kind; see [LICENSE](LICENSE).

Opt-in [shared handler C rules](docs/shared-handler-c-rules.md) provide local damage, Colossus charge, contact dispatch, idle and animation/visibility compatibility under agreement rule 46. Phoenix telekinesis and guard interaction policy remain deferred.
