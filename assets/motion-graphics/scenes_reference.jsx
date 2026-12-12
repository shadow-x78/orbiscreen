// Reference implementation of the storyboard (fallback). Do not give it to the model.
background();
var t;

// S1 0.0-3.5  problem
var h1 = text("Out of screen space?", { x: 960, y: 190, size: 84, color: C.white, weight: "ExtraBold" });
fadeUp(h1, 0.2);
var lp1 = laptop(960, 600, 760);
var w = [[780, 540, 320, 220, C.blue], [1090, 560, 340, 230, C.green], [880, 690, 360, 200, C.yellow], [1060, 670, 300, 190, C.lavender]];
var s1 = [h1].concat(lp1), i, win;
for (i = 0; i < w.length; i++) {
  win = appWindow(w[i][0], w[i][1], w[i][2], w[i][3], w[i][4]);
  popGroup("pile" + i, w[i][0], w[i][1], win, 0.5 + i * 0.45);
  s1 = s1.concat(win);
}
fadeOutAll(s1, 3.2); span(s1, 0, 3.5);

// S2 3.5-7.0  the idle tablet becomes the dot
var h2 = text("That tablet can help.", { x: 960, y: 190, size: 84, color: C.white, weight: "ExtraBold" });
fadeUp(h2, 3.6); fadeOut(h2, 6.3);
var tb2 = tablet(960, 580, 640);
var g2 = popGroup("idle", 960, 580, tb2, 3.7);
key(g2, "Position", [[5.8, [960, 580]], [6.95, [1070, 530]]]);
var sc = g2.property("Transform").property("Scale");
sc.setValueAtTime(5.8, [100, 100]); sc.setValueAtTime(6.95, [17, 17]);
var seed = circle({ name: "seed", x: 1070, y: 530, d: 113, fill: C.blue });
fadeIn(seed, 6.4, 0.5); span(seed, 6.4, 7.0);
span([h2].concat(tb2), 3.5, 7.0);

// S3 7.0-11.0  logo reveal
var lg = logo(960, 420, 360, 7.0);
orbitDot(lg.dot, 960, 420, lg.radius, 7.0, 8.5, -315, 45);
fadeIn(lg.orbit, 7.8);
var wm = wordmark(960, 760, 140); fadeUp(wm, 8.1);
var tag = text("Turn an Android tablet or phone into a second monitor for Linux", { x: 960, y: 855, size: 40, weight: "SemiBold" });
fadeUp(tag, 8.6);
var s3 = lg.all.concat([wm, tag]);
fadeOutAll([lg.ring, lg.dot, wm, tag], 10.7); span(s3, 7.0, 11.0);

// S4 11.0-16.5  extended display
var h4 = text("A real virtual monitor", { x: 960, y: 175, size: 72, color: C.white, weight: "ExtraBold" });
var p4 = text("Move windows across, like on any other screen", { x: 960, y: 250, size: 34, color: C.muted });
fadeUp(h4, 11.1); fadeUp(p4, 11.3);
var lp4 = laptop(660, 620, 720), tb4 = tablet(1420, 640, 500);
var main4 = appWindow(530, 620, 300, 230, C.blue);
var mv = appWindow(850, 600, 280, 200, C.green);
var cur = path({ name: "cursor", x: 880, y: 522, closed: true, fill: C.white, stroke: C.bg, strokeW: 2,
  points: [[0, 0], [0, 36], [9, 28], [16, 43], [24, 39], [17, 25], [29, 25]] });
var g4 = group("moving", 850, 600, mv.concat([cur]));
key(g4, "Position", [[12.4, [850, 600]], [14.2, [1420, 645]]]);
var s4 = [h4, p4].concat(lp4, tb4, main4, mv, [cur]);
fadeInAll(lp4.concat(tb4, main4, mv, [cur]), 11.0); fadeOutAll(s4, 16.2); span(s4, 11.0, 16.5);

// S5 16.5-21.0  touch and stylus
var h5 = text("Touch it. Draw on it.", { x: 960, y: 175, size: 72, color: C.white, weight: "ExtraBold" });
var p5 = text("Touch, keyboard and stylus input flow back to your desktop", { x: 960, y: 250, size: 34, color: C.muted });
fadeUp(h5, 16.6); fadeUp(p5, 16.8);
var tb5 = tablet(960, 620, 1000);
fadeInAll(tb5, 16.5);
var rip = [], pts = [[720, 540], [800, 760]];
for (i = 0; i < 2; i++) {
  t = 17.0 + i * 0.4;
  var c5 = circle({ name: "ripple" + i, x: pts[i][0], y: pts[i][1], d: 60, stroke: C.blue, strokeW: 6 });
  key(c5, "Scale", [[t, [20, 20]], [t + 0.8, [260, 260]]]);
  key(c5, "Opacity", [[t, 100], [t + 0.8, 0]]); span(c5, t, t + 0.8);
}
var st = { x: 1100, y: 620, points: [[-240, 90], [-90, -80], [60, 60], [230, -70]],
  inT: [[0, 0], [-70, 0], [-70, 0], [-70, 0]], outT: [[70, 0], [70, 0], [70, 0], [0, 0]], stroke: C.yellow, strokeW: 14 };
var ps = penStroke(st, 17.8, 19.8);
ps[1].inPoint = 17.6;
var k1 = chip("Multi-touch", 610, 1010, C.blue), k2 = chip("Stylus pressure & tilt on Wayland", 1180, 1010, C.yellow, 600);
fadeInAll(k1, 18.6); fadeInAll(k2, 19.0);
var s5 = [h5, p5].concat(tb5, ps, k1, k2);
fadeOutAll(s5, 20.7); span([h5, p5].concat(tb5, k1, k2), 16.5, 21.0); span(ps[0], 17.8, 21.0); span(ps[1], 17.6, 21.0);

// S6 21.0-24.5  Wi-Fi or USB
var h6 = text("Wi-Fi or USB. Your choice.", { x: 960, y: 175, size: 72, color: C.white, weight: "ExtraBold" });
fadeUp(h6, 21.1);
var lp6 = laptop(520, 600, 520), tb6 = tablet(1440, 600, 420);
var wifi = { x: 1005, y: 540, points: [[-215, 0], [215, 0]], outT: [[120, -150], [0, 0]], inT: [[0, 0], [-120, -150]], stroke: C.blue, strokeW: 5, dash: [14, 16] };
var usb = { x: 1005, y: 660, points: [[-215, 0], [215, 0]], outT: [[120, 150], [0, 0]], inT: [[0, 0], [-120, 150]], stroke: C.peach, strokeW: 8 };
var l1 = drawOn(wifi, 21.4, 22.1), l2 = drawOn(usb, 21.7, 22.4);
var n1 = text("Wi-Fi", { x: 1005, y: 390, size: 40, color: C.blue, weight: "Bold" });
var n2 = text("USB", { x: 1005, y: 840, size: 40, color: C.peach, weight: "Bold" });
fadeIn(n1, 21.8); fadeIn(n2, 22.1);
var pk = [];
for (i = 0; i < 3; i++) {
  pk.push(packet(wifi, C.sapphire, 22.2 + i * 0.45, 23.0 + i * 0.45));
  pk.push(packet(usb, C.yellow, 22.4 + i * 0.45, 23.2 + i * 0.45));
}
var q1 = chip("H.264", 610, 945, C.lavender), q2 = chip("NVENC · VA-API · x264", 960, 945, C.green, 420), q3 = chip("Low latency", 1330, 945, C.blue);
fadeInAll(q1, 22.4); fadeInAll(q2, 22.6); fadeInAll(q3, 22.8);
var fn = text("25–40 ms typical on a tuned Wi-Fi connection", { x: 960, y: 1030, size: 26, color: C.muted });
fadeIn(fn, 23.0);
var s6 = [h6, l1, l2, n1, n2, fn].concat(lp6, tb6, q1, q2, q3);
fadeInAll(lp6.concat(tb6), 21.0); fadeOutAll(s6, 24.2); span(s6, 21.0, 24.5);

// S7 24.5-27.5  desktops
var h7 = text("Made for the Linux desktop", { x: 960, y: 175, size: 72, color: C.white, weight: "ExtraBold" });
fadeUp(h7, 24.6);
var names = ["KDE Plasma", "GNOME", "COSMIC", "Sway", "Hyprland", "X11"], cols = [C.blue, C.lavender, C.peach, C.sapphire, C.green, C.yellow];
var s7 = [h7], ch;
for (i = 0; i < 6; i++) {
  var cx = 660 + (i % 3) * 300, cy = 320 + Math.floor(i / 3) * 100;
  ch = chip(names[i], cx, cy, cols[i], 250);
  popGroup("de" + i, cx, cy, ch, 24.8 + i * 0.12);
  s7 = s7.concat(ch);
}
var term = rect({ x: 960, y: 710, w: 900, h: 280, r: 16, fill: "#0a0d11", stroke: C.line, strokeW: 3 });
var dots = [circle({ x: 545, y: 600, d: 16, fill: C.red }), circle({ x: 575, y: 600, d: 16, fill: C.yellow }), circle({ x: 605, y: 600, d: 16, fill: C.green })];
var cmd = text("$ orbiscreen doctor", { x: 560, y: 700, size: 40, align: "left", font: "JetBrainsMono-Regular" });
typeIn(cmd, 25.4, 22);
var ok = text("✓ ready", { x: 560, y: 780, size: 40, align: "left", color: C.green, font: "JetBrainsMono-Regular" });
fadeIn(ok, 26.5);
var tm = [term, cmd].concat(dots);
fadeInAll(tm, 25.0);
s7 = s7.concat(tm, [ok]);
fadeOutAll(s7, 27.2); span(s7, 24.5, 27.5);

// S8 27.5-30.0  end card
var end = logo(960, 360, 260);
for (i = 0; i < 3; i++) fadeIn(end.all[i], 27.5);
var e1 = wordmark(960, 640, 130), e2 = text("orbiscreen.com", { x: 960, y: 745, size: 52, color: C.blue, weight: "SemiBold" });
var e3 = text("github.com/shadow-x78/orbiscreen", { x: 960, y: 815, size: 32, color: C.muted });
var e4 = text("Open source · GPL-3.0 · Written in Rust", { x: 960, y: 920, size: 30 });
fadeUp(e1, 27.7); fadeUp(e2, 27.9); fadeUp(e3, 28.0); fadeUp(e4, 28.1);
span(end.all.concat([e1, e2, e3, e4]), 27.5, 30.0);
writeLn("layers=" + comp.numLayers);
