# Task: build the Orbiscreen motion graphics video in EffectCraft

LANG = "en"   <!-- change to "ar" for the Arabic version -->

## 1. Your job
Write ONE file, `scenes.jsx`, that builds a 30-second, 1920x1080, 30 fps video.
A tested helper library `orbi_kit.jsx` is attached. It already creates the comp `Main`, the colours and all helpers.
The tool is **EffectCraft** (not After Effects). Its scripting looks like After Effects scripting, but use ONLY the kit helpers below.

Hard rules:
1. Do not edit `orbi_kit.jsx`. Do not redeclare `comp`, `C`, `W`, `H`, `FPS`, `DUR`.
2. ES5 only: `var`, `function`, `for`. No arrow functions, no `let`, no template strings.
3. Call `background()` first. Layers created later are drawn on top.
4. Every layer of a scene must get `span(layer, sceneStart, sceneEnd)`.
5. No external images, footage, audio, plug-ins or third-party logos (no Android robot, no Tux, no KDE/GNOME logos).
6. Use only the text written in this prompt. Do not invent features or numbers.
7. Write all code in one pass, scene by scene, in storyboard order.

## 2. The product (facts you may show)
Orbiscreen turns an Android tablet or phone into a second monitor for a Linux desktop.
It creates a virtual display, streams H.264 (NVENC, VA-API or x264) over Wi-Fi or USB, and sends touch, keyboard and stylus input back.
Desktops: KDE Plasma, GNOME, COSMIC, Sway, Hyprland, X11. Open source, GPL-3.0, written in Rust.
Website `orbiscreen.com`. Code `github.com/shadow-x78/orbiscreen`.

NEVER show: "4095" or any pressure-level number; "no root" as a general claim; "encrypted"; "F-Droid" or "Google Play"; competitor names or comparisons.
Latency may appear only as: "25–40 ms typical on a tuned Wi-Fi connection".
Pressure and tilt may appear only as: "Stylus pressure & tilt on Wayland".

## 3. Visual identity
- Dark background `C.bg` to `C.bg2` with a very faint grid (`background()` does both).
- Accent `C.blue` #89b4fa, logo gradient blue to `C.sapphire` #74c7ec.
- Headlines `C.white`, ExtraBold, 72–84 px. Body `C.text` or `C.muted`, 26–40 px. Inter font. Terminal: JetBrains Mono.
- Wordmark: "ORBI" white + "SCREEN" blue (`wordmark()`).
- Flat design. No neon, no particles, no 3D, no lens flares, no shake.

## 4. Motion language
The logo is a ring (the desktop) with a dot (the new screen) riding its edge. That is the story:
the idle tablet shrinks into the dot, the dot orbits, and the ring becomes the "O" of Orbiscreen.
- Entrances: `fadeUp` for text, `pop` / `popGroup` for objects. Exits: fade 0.3 s before the scene ends.
- All movement is eased (the kit does it). Stagger siblings by 0.12–0.45 s.
- One focal point at a time. A headline stays readable for at least 2.5 s.
- Keep everything at least 80 px inside the frame edges (the footnote at y=1030 is the only exception).

## 5. Kit API (x, y are the CENTRE of a shape; times are seconds)
```
background()
rect({x,y,w,h,r,fill,stroke,strokeW,fillOpacity})      circle({x,y,d,fill,stroke,strokeW,dash})
path({x,y,points,inT,outT,closed,fill,stroke,strokeW,dash})   // points are relative to x,y
drawOn(sameAsPathOr{x,y,d,...}, t0, t1)                // line or ring draws itself
text(str,{x,y,size,color,weight,align,tracking,font,rtl})     // y = baseline
wordmark(x,y,size)          typeIn(leftAlignedTextLayer, t0, charsPerSecond)
laptop(x,y,w)  tablet(x,y,w)  appWindow(x,y,w,h,accent)       // each returns an ARRAY of layers
chip(label,x,y,color,width)                            // returns [box,label]
logo(x,y,size,drawFrom)  -> {ring,orbit,dot,all,radius}
orbitDot(logo.dot, cx,cy, logo.radius, t0,t1, deg0,deg1)      // final logo position is 45 deg
key(layer,"Position"|"Scale"|"Rotation"|"Opacity",[[t,value],...])
fadeIn(layer,t,dur) fadeOut(layer,t,dur) fadeUp(layer,t) pop(layer,t)
fadeInAll(array,t) fadeOutAll(array,t) span(layerOrArray,t0,t1)
group(name,x,y,array) -> null to move/scale all      popGroup(name,x,y,array,t) -> same null
penStroke(pathOptions,t0,t1) -> [line,pen]           follow(layer,pathOptions,t0,t1)
packet(pathOptions,color,t0,t1)
```
Notes: for a group, fade its CHILDREN (`fadeOutAll`), never the null. Give each group a unique name.

## 6. Storyboard
Position of each item is (x,y). "w" = width.

**S1 · 0.0–3.5 · Problem**
- Headline (960,190) size 84: "Out of screen space?" — fadeUp at 0.2.
- laptop(960,600,760).
- Four windows popGroup one after another at 0.5, 0.95, 1.4, 1.85:
  (780,540,320x220,blue) (1090,560,340x230,green) (880,690,360x200,yellow) (1060,670,300x190,lavender).
- fadeOutAll at 3.2.

**S2 · 3.5–7.0 · The idle tablet**
- Headline (960,190): "That tablet can help." — fadeUp 3.6, fadeOut 6.3.
- tablet(960,580,640), popGroup at 3.7. From 5.8 to 6.95 the group moves (960,580)→(1070,530) and scales 100→17.
- A filled blue circle d=113 at (1070,530) fades in 6.4–6.9. This is the "dot" that S3 continues with.

**S3 · 7.0–11.0 · Logo reveal**
- logo(960,420,360, 7.0): the ring draws itself; fadeIn the orbit at 7.8.
- orbitDot from 7.0 to 8.5, degrees -315 → 45 (it starts exactly where the S2 dot ended).
- wordmark(960,760,140) fadeUp 8.1.
- (960,855) size 40 SemiBold: "Turn an Android tablet or phone into a second monitor for Linux" — fadeUp 8.6.
- Fade out at 10.7.

**S4 · 11.0–16.5 · Extended display**
- Headline (960,175) size 72: "A real virtual monitor". Sub (960,250) size 34 muted: "Move windows across, like on any other screen".
- laptop(660,620,720), tablet(1420,640,500). Static blue window (530,620,300x230).
- Green window (850,600,280x200) plus a white mouse-arrow path whose tip is at (880,522), grouped. From 12.4 to 14.2 the group moves (850,600)→(1420,645), from laptop onto tablet. This is the key moment: hold it until 16.2.

**S5 · 16.5–21.0 · Touch and stylus**
- Headline (960,175): "Touch it. Draw on it." Sub (960,250): "Touch, keyboard and stylus input flow back to your desktop".
- tablet(960,620,1000).
- Two touch ripples (blue ring d=60, scale 20→260%, opacity 100→0 in 0.8 s) at (720,540) t=17.0 and (800,760) t=17.4.
- penStroke 17.8–19.8: x=1100,y=620, points [[-240,90],[-90,-80],[60,60],[230,-70]],
  inT [[0,0],[-70,0],[-70,0],[-70,0]], outT [[70,0],[70,0],[70,0],[0,0]], stroke yellow, strokeW 14.
- chip "Multi-touch" (610,1010) at 18.6; chip "Stylus pressure & tilt on Wayland" (1180,1010,w=600) at 19.0.

**S6 · 21.0–24.5 · Connection**
- Headline (960,175): "Wi-Fi or USB. Your choice."
- laptop(520,600,520), tablet(1440,600,420).
- Wi-Fi: dashed blue arc ABOVE: x=1005,y=540, points [[-215,0],[215,0]], outT [[120,-150],[0,0]], inT [[0,0],[-120,-150]], drawOn 21.4–22.1. Label "Wi-Fi" (1005,390).
- USB: solid peach cable BELOW: same but y=660 and +150 instead of -150, drawOn 21.7–22.4. Label "USB" (1005,840).
- 3 packets on each path from 22.2, 0.45 s apart, each travels 0.8 s.
- chips at y=945: "H.264" (610), "NVENC · VA-API · x264" (960,w=420), "Low latency" (1330).
- (960,1030) size 26 muted: "25–40 ms typical on a tuned Wi-Fi connection".

**S7 · 24.5–27.5 · Desktops**
- Headline (960,175): "Made for the Linux desktop".
- Six chips w=250, popGroup staggered 0.12 s from 24.8: x = 660, 960, 1260; y = 320, 420: KDE Plasma, GNOME, COSMIC, Sway, Hyprland, X11.
- Terminal: rect (960,710,900x280, fill "#0a0d11", stroke line) with three small dots at (545,600) (575,600) (605,600).
- Left-aligned at (560,700) size 40 JetBrainsMono-Regular: "$ orbiscreen doctor" with typeIn from 25.4 at 22 chars/s.
- At 26.5, (560,780) green: "✓ ready".

**S8 · 27.5–30.0 · End card (no exit fade)**
- logo(960,360,260) fades in. wordmark(960,640,130).
- "orbiscreen.com" (960,745) size 52 blue. "github.com/shadow-x78/orbiscreen" (960,815) size 32 muted.
- "Open source · GPL-3.0 · Written in Rust" (960,920) size 30.
- Everything still from 28.5 to 30.

## 7. Arabic version (only if LANG = "ar")
Pass `rtl:true` to every Arabic `text()`. Keep chips, terminal, wordmark and URLs in English.
Before a number inside Arabic text put `\u200E` (example: `"الزمن المعتاد \u200E25–40 ms"`).
| English | Arabic |
|---|---|
| Out of screen space? | مساحة الشاشة لا تكفي؟ |
| That tablet can help. | تابلتك جاهز للمساعدة. |
| Turn an Android tablet or phone into a second monitor for Linux | حوّل تابلت أو هاتف Android إلى شاشة ثانية لـ Linux |
| A real virtual monitor | شاشة افتراضية حقيقية |
| Move windows across, like on any other screen | انقل النوافذ إليها كأي شاشة أخرى |
| Touch it. Draw on it. | المسها. وارسم عليها. |
| Touch, keyboard and stylus input flow back to your desktop | اللمس ولوحة المفاتيح والقلم تعود إلى سطح مكتبك |
| Wi-Fi or USB. Your choice. | Wi-Fi أو USB. كما تحب. |
| 25–40 ms typical on a tuned Wi-Fi connection | \u200E25–40 ms في المعتاد على شبكة Wi-Fi مضبوطة |
| Made for the Linux desktop | مصممة لسطح مكتب Linux |
| Open source · GPL-3.0 · Written in Rust | مفتوح المصدر · GPL-3.0 · مكتوب بـ Rust |

## 8. Build, check, render
`FONTS` is the folder `clients/web/fonts` of the Orbiscreen repo (needed for Arabic).
```
cat orbi_kit.jsx scenes.jsx > build.jsx
export EFFECTCRAFT_FONT_DIRS="$FONTS"
effectcraft-cli script build.jsx --save-as orbiscreen.ecproj
effectcraft-cli render-frame orbiscreen.ecproj --comp Main --time 2.8 --max-side 960 --out f.png
effectcraft-cli render orbiscreen.ecproj --comp Main --out orbiscreen.mp4
```
If you can run commands: render frames at 2.8, 5.0, 6.8, 9.8, 13.3, 15.5, 20.2, 23.3, 26.9, 29.5 and LOOK at them.
Fix only: overlapping or clipped text, a layer visible outside its scene, a script error (it reports file:line:col).
Then render once. If you cannot run commands: reply with `scenes.jsx` only, no explanation.
