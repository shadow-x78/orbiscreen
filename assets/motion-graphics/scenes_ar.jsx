// scenes_ar.jsx: Orbiscreen 30-second promo video (Arabic)
// LANG = "ar"

// Custom background without grid
var bgLayer = comp.layers.addSolid(hex(C.bg), "background", W, H, 1);
bgLayer.startTime = 0;
bgLayer.outPoint = DUR;

// ========== S1: Problem (0.0-3.5) ==========
var s1h = text("مساحة الشاشة لا تكفي؟", { x: 960, y: 190, size: 84, color: C.white, weight: "ExtraBold", rtl: true });
fadeUp(s1h, 0.2);
span(s1h, 0, 3.5);

var s1laptop = laptop(960, 600, 760);
popGroup("s1laptop", 960, 600, s1laptop, 0.4);
span(s1laptop, 0, 3.5);

var s1w1 = appWindow(780, 540, 320, 220, C.blue);
var s1w2 = appWindow(1090, 560, 340, 230, C.green);
var s1w3 = appWindow(880, 690, 360, 200, C.yellow);
var s1w4 = appWindow(1060, 670, 300, 190, C.lavender);
popGroup("s1w1", 780, 540, s1w1, 0.6);
popGroup("s1w2", 1090, 560, s1w2, 0.9);
popGroup("s1w3", 880, 690, s1w3, 1.2);
popGroup("s1w4", 1060, 670, s1w4, 1.5);
span(s1w1, 0, 3.5);
span(s1w2, 0, 3.5);
span(s1w3, 0, 3.5);
span(s1w4, 0, 3.5);

fadeOutAll([s1h].concat(s1laptop).concat(s1w1).concat(s1w2).concat(s1w3).concat(s1w4), 3.2);

// ========== S2: The idle tablet (3.5-6.5) ==========
var s2h = text("تابلتك جاهز للمساعدة", { x: 960, y: 190, size: 84, color: C.white, weight: "ExtraBold", rtl: true });
fadeUp(s2h, 3.7);
fadeOut(s2h, 6.0);
span(s2h, 3.5, 6.5);

var s2tab = tablet(960, 580, 640);
var s2grp = popGroup("s2tablet", 960, 580, s2tab, 3.9);
key(s2grp, "Position", [[5.0, [960, 580]], [5.9, [1070, 530]]]);
key(s2grp, "Scale", [[5.0, [100, 100]], [5.9, [17, 17]]]);
span(s2tab, 3.5, 6.5);
fadeOutAll(s2tab, 5.7);

var s2dot = circle({ x: 1070, y: 530, d: 113, fill: C.blue });
fadeIn(s2dot, 5.8, 0.4);
span(s2dot, 3.5, 6.5);

// ========== S3: Logo reveal (6.5-10.5) ==========
var s3logo = logo(960, 420, 360, 6.5);
fadeIn(s3logo.orbit, 7.2);
orbitDot(s3logo.dot, 960, 420, s3logo.radius, 6.5, 8.0, -315, 45);
span(s3logo.all, 6.5, 10.5);

var s3wm = wordmark(960, 760, 140);
fadeUp(s3wm, 7.8);
span(s3wm, 6.5, 10.5);

var s3tag = text("حوّل تابلت أو هاتف Android إلى شاشة ثانية لـ Linux", { x: 960, y: 855, size: 40, weight: "SemiBold", rtl: true });
fadeUp(s3tag, 8.3);
span(s3tag, 6.5, 10.5);

fadeOutAll(s3logo.all.concat([s3wm, s3tag]), 10.2);

// ========== S4: Extended display (10.5-14.5) ==========
var s4h = text("شاشة افتراضية حقيقية", { x: 960, y: 175, size: 72, color: C.white, weight: "ExtraBold", rtl: true });
var s4sub = text("انقل النوافذ إليها كأي شاشة أخرى", { x: 960, y: 250, size: 34, color: C.muted, rtl: true });
fadeUp(s4h, 10.7);
fadeUp(s4sub, 11.0);
span([s4h, s4sub], 10.5, 14.5);

var s4laptop = laptop(660, 620, 720);
var s4tablet = tablet(1420, 640, 500);
popGroup("s4laptop", 660, 620, s4laptop, 10.8);
popGroup("s4tablet", 1420, 640, s4tablet, 11.1);
span(s4laptop, 10.5, 14.5);
span(s4tablet, 10.5, 14.5);

var s4static = appWindow(530, 620, 300, 230, C.blue);
popGroup("s4static", 530, 620, s4static, 11.3);
span(s4static, 10.5, 14.5);

var s4win = appWindow(850, 600, 280, 200, C.green);

var s4cursor = path({ 
  x: 880, y: 522, 
  closed: true, 
  fill: C.white,
  stroke: "#000000",
  strokeW: 2,
  points: [[0, 0], [0, 22], [6, 16], [10, 26], [14, 24], [10, 14], [19, 14]]
});

var s4moving = s4win.concat([s4cursor]);
var s4grp = popGroup("s4moving", 850, 600, s4moving, 11.6);
key(s4grp, "Position", [[12.0, [850, 600]], [13.2, [1420, 645]]]);
span(s4moving, 10.5, 14.5);

fadeOutAll([s4h, s4sub].concat(s4laptop).concat(s4tablet).concat(s4static).concat(s4moving), 14.2);

// ========== S5: Touch and stylus (14.5-18.5) ==========
var s5h = text("المسها. وارسم عليها", { x: 960, y: 175, size: 72, color: C.white, weight: "ExtraBold", rtl: true });
var s5sub = text("اللمس ولوحة المفاتيح والقلم تعود إلى سطح مكتبك", { x: 960, y: 250, size: 34, color: C.muted, rtl: true });
fadeUp(s5h, 14.7);
fadeUp(s5sub, 15.0);
span([s5h, s5sub], 14.5, 18.5);

var s5tab = tablet(960, 620, 1000);
popGroup("s5tablet", 960, 620, s5tab, 14.8);
span(s5tab, 14.5, 18.5);

var s5ripple1 = circle({ x: 720, y: 540, d: 60, stroke: C.blue, strokeW: 4 });
key(s5ripple1, "Scale", [[15.5, [20, 20]], [16.3, [300, 300]]]);
key(s5ripple1, "Opacity", [[15.5, 100], [16.3, 0]]);
span(s5ripple1, 14.5, 18.5);

var s5ripple2 = circle({ x: 800, y: 760, d: 60, stroke: C.blue, strokeW: 4 });
key(s5ripple2, "Scale", [[15.9, [20, 20]], [16.7, [300, 300]]]);
key(s5ripple2, "Opacity", [[15.9, 100], [16.7, 0]]);
span(s5ripple2, 14.5, 18.5);

var s5stroke = penStroke({
  x: 1100, y: 620,
  points: [[-240, 90], [-90, -80], [60, 60], [230, -70]],
  inT: [[0, 0], [-70, 0], [-70, 0], [-70, 0]],
  outT: [[70, 0], [70, 0], [70, 0], [0, 0]],
  stroke: C.yellow, strokeW: 18
}, 15.8, 17.2);
span(s5stroke, 14.5, 18.5);

var s5chip1 = chip("اللمس المتعدد", 440, 1010, C.blue, 280);
pop(s5chip1[0], 17.3);
pop(s5chip1[1], 17.3);
span(s5chip1, 14.5, 18.5);

var s5chip2 = chip("ضغط القلم وإمالته", 960, 1010, C.yellow, 320);
pop(s5chip2[0], 17.6);
pop(s5chip2[1], 17.6);
span(s5chip2, 14.5, 18.5);

var s5chip3 = chip("Wayland", 1420, 1010, C.lavender, 200);
pop(s5chip3[0], 17.9);
pop(s5chip3[1], 17.9);
span(s5chip3, 14.5, 18.5);

fadeOutAll([s5h, s5sub].concat(s5tab).concat(s5chip1).concat(s5chip2).concat(s5chip3).concat(s5stroke), 18.2);

// ========== S6: Connection (18.5-23.0) ==========
var s6h = text("Wi-Fi أو USB. كما تحب", { x: 960, y: 175, size: 72, color: C.white, weight: "ExtraBold", rtl: true });
fadeUp(s6h, 18.7);
span(s6h, 18.5, 23.0);

var s6laptop = laptop(520, 600, 520);
var s6tablet = tablet(1440, 600, 420);
popGroup("s6laptop", 520, 600, s6laptop, 18.9);
popGroup("s6tablet", 1440, 600, s6tablet, 19.2);
span(s6laptop, 18.5, 23.0);
span(s6tablet, 18.5, 23.0);

var s6wifi = drawOn({
  x: 1005, y: 540,
  points: [[-215, 0], [215, 0]],
  inT: [[0, 0], [-120, -150]],
  outT: [[120, -150], [0, 0]],
  stroke: C.blue, strokeW: 6, dash: [16, 12]
}, 19.3, 19.9);
span(s6wifi, 18.5, 23.0);

var s6wifiLabel = text("Wi-Fi", { x: 1005, y: 390, size: 32, color: C.blue, weight: "SemiBold" });
fadeIn(s6wifiLabel, 19.8);
span(s6wifiLabel, 18.5, 23.0);

var s6usb = drawOn({
  x: 1005, y: 660,
  points: [[-215, 0], [215, 0]],
  inT: [[0, 0], [-120, 150]],
  outT: [[120, 150], [0, 0]],
  stroke: C.peach, strokeW: 6
}, 19.6, 20.2);
span(s6usb, 18.5, 23.0);

var s6usbLabel = text("USB", { x: 1005, y: 840, size: 32, color: C.peach, weight: "SemiBold" });
fadeIn(s6usbLabel, 20.1);
span(s6usbLabel, 18.5, 23.0);

var s6wifiPath = {
  x: 1005, y: 540,
  points: [[-215, 0], [215, 0]],
  inT: [[0, 0], [-120, -150]],
  outT: [[120, -150], [0, 0]]
};
var s6usbPath = {
  x: 1005, y: 660,
  points: [[-215, 0], [215, 0]],
  inT: [[0, 0], [-120, 150]],
  outT: [[120, 150], [0, 0]]
};

packet(s6wifiPath, C.blue, 20.0, 20.7);
packet(s6wifiPath, C.blue, 20.4, 21.1);

packet(s6usbPath, C.peach, 20.0, 20.7);
packet(s6usbPath, C.peach, 20.4, 21.1);

var s6chip1 = chip("H.264", 440, 945, C.blue, 200);
var s6chip2 = chip("NVENC · VA-API · x264", 850, 945, C.green, 420);
var s6chip3 = chip("زمن استجابة منخفض", 1330, 945, C.yellow, 380);
pop(s6chip1[0], 20.5); pop(s6chip1[1], 20.5);
pop(s6chip2[0], 20.7); pop(s6chip2[1], 20.7);
pop(s6chip3[0], 20.9); pop(s6chip3[1], 20.9);
span(s6chip1, 18.5, 23.0);
span(s6chip2, 18.5, 23.0);
span(s6chip3, 18.5, 23.0);

var s6footnote = text("\u200E25–40 ms في المعتاد على شبكة Wi-Fi مضبوطة", { x: 960, y: 1030, size: 26, color: C.muted, rtl: true });
fadeIn(s6footnote, 21.3);
span(s6footnote, 18.5, 23.0);

fadeOutAll([s6h].concat(s6laptop).concat(s6tablet).concat([s6wifi, s6wifiLabel, s6usb, s6usbLabel]).concat(s6chip1).concat(s6chip2).concat(s6chip3).concat([s6footnote]), 22.7);

// ========== S7: Desktops (23.0-27.0) ==========
var s7h = text("مصممة لسطح مكتب Linux", { x: 960, y: 175, size: 72, color: C.white, weight: "ExtraBold", rtl: true });
fadeUp(s7h, 23.2);
span(s7h, 23.0, 27.0);

var s7chip1 = chip("KDE Plasma", 660, 320, C.blue, 250);
var s7chip2 = chip("GNOME", 960, 320, C.green, 250);
var s7chip3 = chip("COSMIC", 1260, 320, C.lavender, 250);
var s7chip4 = chip("Sway", 660, 420, C.yellow, 250);
var s7chip5 = chip("Hyprland", 960, 420, C.peach, 250);
var s7chip6 = chip("X11", 1260, 420, C.red, 250);

pop(s7chip1[0], 23.5); pop(s7chip1[1], 23.5);
pop(s7chip2[0], 23.6); pop(s7chip2[1], 23.6);
pop(s7chip3[0], 23.7); pop(s7chip3[1], 23.7);
pop(s7chip4[0], 23.8); pop(s7chip4[1], 23.8);
pop(s7chip5[0], 23.9); pop(s7chip5[1], 23.9);
pop(s7chip6[0], 24.0); pop(s7chip6[1], 24.0);

span(s7chip1, 23.0, 27.0);
span(s7chip2, 23.0, 27.0);
span(s7chip3, 23.0, 27.0);
span(s7chip4, 23.0, 27.0);
span(s7chip5, 23.0, 27.0);
span(s7chip6, 23.0, 27.0);

var s7term = rect({ x: 960, y: 710, w: 900, h: 280, r: 16, fill: "#0a0d11", stroke: C.line, strokeW: 2 });
pop(s7term, 24.0);
span(s7term, 23.0, 27.0);

var s7dot1 = circle({ x: 545, y: 600, d: 14, fill: C.red });
var s7dot2 = circle({ x: 575, y: 600, d: 14, fill: C.yellow });
var s7dot3 = circle({ x: 605, y: 600, d: 14, fill: C.green });
fadeIn(s7dot1, 24.1, 0.2);
fadeIn(s7dot2, 24.1, 0.2);
fadeIn(s7dot3, 24.1, 0.2);
span([s7dot1, s7dot2, s7dot3], 23.0, 27.0);

var s7cmd = text("$ orbiscreen doctor", { x: 560, y: 700, size: 40, font: "JetBrainsMono-Regular", align: "left" });
fadeIn(s7cmd, 24.2, 0.1);
typeIn(s7cmd, 24.2, 25);
span(s7cmd, 23.0, 27.0);

var s7ready = text("✓ ready", { x: 560, y: 780, size: 40, color: C.green, font: "JetBrainsMono-Regular", align: "left" });
fadeIn(s7ready, 25.0, 0.3);
span(s7ready, 23.0, 27.0);

fadeOutAll([s7h].concat(s7chip1).concat(s7chip2).concat(s7chip3).concat(s7chip4).concat(s7chip5).concat(s7chip6).concat([s7term, s7dot1, s7dot2, s7dot3, s7cmd, s7ready]), 26.7);

// ========== S8: End card (27.0-30.0) - no exit fade ==========
var s8logo = logo(960, 360, 260);
fadeInAll(s8logo.all, 27.2);
span(s8logo.all, 27.0, 30.0);

var s8wm = wordmark(960, 640, 130);
fadeIn(s8wm, 27.3);
span(s8wm, 27.0, 30.0);

var s8url1 = text("orbiscreen.com", { x: 960, y: 745, size: 52, color: C.blue, weight: "SemiBold" });
fadeIn(s8url1, 27.5);
span(s8url1, 27.0, 30.0);

var s8url2 = text("github.com/shadow-x78/orbiscreen", { x: 960, y: 815, size: 32, color: C.muted });
fadeIn(s8url2, 27.7);
span(s8url2, 27.0, 30.0);

var s8credits = text("مفتوح المصدر · GPL-3.0 · مكتوب بـ Rust", { x: 960, y: 920, size: 30, color: C.text, rtl: true });
fadeIn(s8credits, 27.9);
span(s8credits, 27.0, 30.0);
