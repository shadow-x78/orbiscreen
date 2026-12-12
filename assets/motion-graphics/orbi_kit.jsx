// orbi_kit.jsx: tested helpers for the Orbiscreen video (EffectCraft 0.26.0)
// Do not edit. Put scenes in scenes.jsx, then: cat orbi_kit.jsx scenes.jsx > build.jsx

var W = 1920, H = 1080, FPS = 30, DUR = 30;

function hex(h) {
  return [parseInt(h.substr(1, 2), 16) / 255, parseInt(h.substr(3, 2), 16) / 255, parseInt(h.substr(5, 2), 16) / 255];
}

var C = {
  bg: "#11111b", bg2: "#181825", surface: "#1e1e2e", line: "#313244",
  text: "#cdd6f4", muted: "#a6adc8", white: "#ffffff",
  blue: "#89b4fa", sapphire: "#74c7ec", lavender: "#b4befe",
  green: "#a6e3a1", yellow: "#f9e2af", peach: "#fab387", red: "#f38ba8"
};

var comp = app.project.items.addComp("Main", W, H, 1, DUR, FPS);
comp.openInViewer();
comp.motionBlur = true;

// ---------- internal ----------
function _group(layer) {
  return layer.property("ADBE Root Vectors Group").addProperty("ADBE Vector Group").property("ADBE Vectors Group");
}
function _paint(gc, o) {
  // In a shape group the stroke is added before the fill so it draws on top.
  if (o.stroke) {
    var s = gc.addProperty("ADBE Vector Graphic - Stroke");
    s.property("ADBE Vector Stroke Color").setValue(hex(o.stroke));
    s.property("ADBE Vector Stroke Width").setValue(o.strokeW || 4);
    s.property("ADBE Vector Stroke Line Cap").setValue(2);
    if (o.strokeOpacity !== undefined) s.property("ADBE Vector Stroke Opacity").setValue(o.strokeOpacity);
    if (o.dash) {
      var d = s.property("ADBE Vector Stroke Dashes");
      d.addProperty("ADBE Vector Stroke Dash 1").setValue(o.dash[0]);
      d.addProperty("ADBE Vector Stroke Gap 1").setValue(o.dash[1]);
    }
  }
  if (o.fill) {
    var f = gc.addProperty("ADBE Vector Graphic - Fill");
    f.property("ADBE Vector Fill Color").setValue(hex(o.fill));
    if (o.fillOpacity !== undefined) f.property("ADBE Vector Fill Opacity").setValue(o.fillOpacity);
  }
}
function _place(layer, o) {
  layer.motionBlur = true;
  layer.property("Transform").property("Position").setValue([o.x, o.y]);
  if (o.name) layer.name = o.name;
  return layer;
}

// ---------- shapes (x, y = CENTER of the shape, in comp pixels) ----------
function rect(o) { // {name,x,y,w,h,r,fill,stroke,strokeW,fillOpacity}
  var l = comp.layers.addShape(), gc = _group(l);
  var p = gc.addProperty("ADBE Vector Shape - Rect");
  p.property("ADBE Vector Rect Size").setValue([o.w, o.h]);
  p.property("ADBE Vector Rect Roundness").setValue(o.r || 0);
  _paint(gc, o);
  return _place(l, o);
}
function circle(o) { // {name,x,y,d,fill,stroke,strokeW,dash}
  var l = comp.layers.addShape(), gc = _group(l);
  gc.addProperty("ADBE Vector Shape - Ellipse").property("ADBE Vector Ellipse Size").setValue([o.d, o.d]);
  _paint(gc, o);
  return _place(l, o);
}
function _pathLayer(o) { // points are relative to (o.x, o.y)
  var l = comp.layers.addShape(), gc = _group(l);
  var sh = new Shape(), n = o.points.length, zero = [], i;
  for (i = 0; i < n; i++) zero.push([0, 0]);
  sh.vertices = o.points;
  sh.inTangents = o.inT || zero;
  sh.outTangents = o.outT || zero;
  sh.closed = !!o.closed;
  gc.addProperty("ADBE Vector Shape - Group").property("ADBE Vector Shape").setValue(sh);
  return { layer: l, gc: gc };
}
function path(o) { // {name,x,y,points,inT,outT,closed,stroke,strokeW,fill,dash}
  var p = _pathLayer(o);
  _paint(p.gc, o);
  return _place(p.layer, o);
}
// Draw-on line: trim goes 0 -> 100 between t0 and t1. kind: path (default) or circle.
function drawOn(o, t0, t1) { // same options as path(), or {d:...} for a circle
  var l, gc, p;
  if (o.d) {
    l = comp.layers.addShape(); gc = _group(l);
    gc.addProperty("ADBE Vector Shape - Ellipse").property("ADBE Vector Ellipse Size").setValue([o.d, o.d]);
  } else {
    p = _pathLayer(o); l = p.layer; gc = p.gc;
  }
  var end = gc.addProperty("ADBE Vector Filter - Trim").property("ADBE Vector Trim End");
  _paint(gc, o);
  _keys(end, [[t0, 0], [t1, 100]], 75);
  return _place(l, o);
}

// ---------- text ----------
// weight: Regular | Medium | SemiBold | Bold | ExtraBold (Inter, bundled)
function text(str, o) { // {name,x,y,size,color,weight,align:"center"|"left"|"right",tracking,font,rtl}
  var l = comp.layers.addText(str);
  var src = l.property("Source Text"), td = src.value;
  td.resetCharStyle();
  td.fontSize = o.size || 48;
  td.applyFill = true; td.applyStroke = false;
  td.fillColor = hex(o.color || C.text);
  td.font = o.font || ((o.rtl ? "NotoKufiArabic-" : "Inter-") + (o.weight || "Regular"));
  td.tracking = o.tracking || 0;
  td.justification = o.align === "left" ? ParagraphJustification.LEFT_JUSTIFY
    : o.align === "right" ? ParagraphJustification.RIGHT_JUSTIFY
    : ParagraphJustification.CENTER_JUSTIFY;
  src.setValue(td);
  _place(l, o);
  if (o.rtl) app.run("layer.setText", { layer: "#" + l.index, direction: "rtl" });
  return l;
}
// Two-colour wordmark. x,y = centre of the baseline.
function wordmark(x, y, size) {
  var l = text("ORBISCREEN", { name: "wordmark", x: x, y: y, size: size, color: C.white, weight: "ExtraBold", tracking: -20 });
  app.run("layer.setText", { layer: "#" + l.index, range: [4, 10], fill: C.blue });
  return l;
}

// ---------- animation ----------
function _keys(prop, keys, influence) {
  var i;
  for (i = 0; i < keys.length; i++) prop.setValueAtTime(keys[i][0], keys[i][1]);
  var n = prop.value instanceof Array ? prop.value.length : 1;
  // Spatial properties (position, anchor point) take ONE ease, the others one per dimension.
  if (prop.matchName === "ADBE Position" || prop.matchName === "ADBE Anchor Point") n = 1;
  var ease = [], j;
  for (j = 0; j < n; j++) ease.push(new KeyframeEase(0, influence || 70));
  for (i = 1; i <= prop.numKeys; i++) prop.setTemporalEaseAtKey(i, ease, ease);
}
// prop: "Position" | "Scale" | "Rotation" | "Opacity". keys: [[seconds, value], ...]
function key(layer, prop, keys, influence) {
  _keys(layer.property("Transform").property(prop), keys, influence);
  return layer;
}
function fadeIn(layer, t, dur) { return key(layer, "Opacity", [[t, 0], [t + (dur || 0.4), 100]]); }
function fadeOut(layer, t, dur) { // safe after fadeIn: adds two more keys
  var op = layer.property("Transform").property("Opacity");
  op.setValueAtTime(t, 100); op.setValueAtTime(t + (dur || 0.3), 0);
  return layer;
}
function fadeUp(layer, t, dist) {
  var p = layer.property("Transform").property("Position").value;
  key(layer, "Position", [[t, [p[0], p[1] + (dist || 40)]], [t + 0.6, [p[0], p[1]]]]);
  return fadeIn(layer, t, 0.4);
}
function pop(layer, t) {
  key(layer, "Scale", [[t, [0, 0]], [t + 0.3, [108, 108]], [t + 0.45, [100, 100]]], 60);
  return fadeIn(layer, t, 0.1);
}
// A layer is visible only between t0 and t1.
function span(layers, t0, t1) {
  var list = layers instanceof Array ? layers : [layers], i;
  for (i = 0; i < list.length; i++) { list[i].inPoint = t0; list[i].outPoint = t1; }
}
function each(layers, fn) { var i; for (i = 0; i < layers.length; i++) fn(layers[i]); }
function fadeInAll(layers, t, dur) { each(layers, function (l) { fadeIn(l, t, dur); }); }
function fadeOutAll(layers, t, dur) { each(layers, function (l) { fadeOut(l, t, dur); }); }
// Pop a whole group from its centre (x, y). Returns the null so you can move it later.
function popGroup(name, x, y, layers, t) {
  var n = group(name, x, y, layers);
  key(n, "Scale", [[t, [0, 0]], [t + 0.3, [106, 106]], [t + 0.45, [100, 100]]], 60);
  return n;
}
// Null controller: move/scale it to move the whole group. Call BEFORE keying the null.
function group(name, x, y, children) {
  var n = comp.layers.addNull(), i;
  n.name = name;
  n.property("Transform").property("Anchor Point").setValue([0, 0]);
  n.property("Transform").property("Position").setValue([x, y]);
  for (i = 0; i < children.length; i++) children[i].parent = n;
  return n;
}

// ---------- brand ----------
// p0, p1: for the bg solid = comp pixels. For shape layers = offsets from the shape centre.
function gradient(layer, from, to, p0, p1) {
  if (!(layer.source)) { // shape layer: effect space is comp-sized, centred on the content
    p0 = [W / 2 + p0[0], H / 2 + p0[1]];
    p1 = [W / 2 + p1[0], H / 2 + p1[1]];
  }
  var fx = layer.property("ADBE Effect Parade").addProperty("ADBE Ramp");
  fx.property(1).setValue(p0); fx.property(2).setValue(hex(from));
  fx.property(3).setValue(p1); fx.property(4).setValue(hex(to));
  return layer;
}
// Official mark on its 512 grid. size = outer diameter of the ring in px.
// drawFrom (optional): second at which the ring starts drawing itself (takes 1 s).
function logo(x, y, size, drawFrom) {
  var k = size / 420; // 362 centreline + 58 stroke
  var off = 128 * k;
  var ro = { name: "logoRing", x: x, y: y, d: 362 * k, stroke: C.blue, strokeW: 58 * k };
  var ring = drawFrom === undefined ? circle(ro) : drawOn(ro, drawFrom, drawFrom + 1);
  var orbit = circle({ name: "logoOrbit", x: x, y: y, d: 468 * k, stroke: C.blue, strokeW: 2, dash: [10, 12], strokeOpacity: 25 });
  var dot = circle({ name: "logoDot", x: x + off, y: y + off, d: 132 * k, fill: C.blue, stroke: C.lavender, strokeW: 2 });
  gradient(ring, C.blue, C.sapphire, [-size / 2, -size / 2], [size / 2, size / 2]);
  gradient(dot, C.blue, C.sapphire, [-66 * k, -66 * k], [66 * k, 66 * k]);
  return { ring: ring, orbit: orbit, dot: dot, all: [ring, orbit, dot], radius: 181 * k };
}
// Points on the ring centreline for orbiting; 0 deg = right, 90 = down. Final logo angle = 45.
function onOrbit(cx, cy, radius, deg) {
  var a = deg * Math.PI / 180;
  return [cx + radius * Math.cos(a), cy + radius * Math.sin(a)];
}
function orbitDot(layer, cx, cy, radius, t0, t1, deg0, deg1) {
  var pos = layer.property("Transform").property("Position"), steps = 24, i, u, e;
  for (i = 0; i <= steps; i++) {
    u = i / steps; e = 1 - Math.pow(1 - u, 3);
    pos.setValueAtTime(t0 + (t1 - t0) * u, onOrbit(cx, cy, radius, deg0 + (deg1 - deg0) * e));
  }
  return layer;
}

// ---------- follow a path (same o as path()) ----------
function _sample(o) { // returns points along the path with cumulative length
  var pts = o.points, n = pts.length, out = [], len = 0, s, i, t, u, a, b, c, d, p, prev = null;
  for (s = 0; s < n - 1; s++) {
    a = pts[s]; d = pts[s + 1];
    b = [a[0] + (o.outT ? o.outT[s][0] : 0), a[1] + (o.outT ? o.outT[s][1] : 0)];
    c = [d[0] + (o.inT ? o.inT[s + 1][0] : 0), d[1] + (o.inT ? o.inT[s + 1][1] : 0)];
    for (i = 0; i <= 30; i++) {
      t = i / 30; u = 1 - t;
      p = [o.x + u * u * u * a[0] + 3 * u * u * t * b[0] + 3 * u * t * t * c[0] + t * t * t * d[0],
           o.y + u * u * u * a[1] + 3 * u * u * t * b[1] + 3 * u * t * t * c[1] + t * t * t * d[1]];
      if (prev) len += Math.sqrt((p[0] - prev[0]) * (p[0] - prev[0]) + (p[1] - prev[1]) * (p[1] - prev[1]));
      out.push([p[0], p[1], len]); prev = p;
    }
  }
  return out;
}
// Move a layer along the path at constant speed from t0 to t1.
function follow(layer, o, t0, t1) {
  var s = _sample(o), total = s[s.length - 1][2], pos = layer.property("Transform").property("Position");
  var frames = Math.round((t1 - t0) * FPS), f, want, j = 0;
  for (f = 0; f <= frames; f++) {
    want = total * f / frames;
    while (j < s.length - 1 && s[j][2] < want) j++;
    pos.setValueAtTime(t0 + f / FPS, [s[j][0], s[j][1]]);
  }
  return layer;
}
// Stylus stroke: the line appears exactly under the moving pen tip. Returns [line, pen].
function penStroke(o, t0, t1) {
  var line = drawOn(o, t0, t1);
  var end = line.property("ADBE Root Vectors Group").property(1).property("ADBE Vectors Group").property("ADBE Vector Filter - Trim").property("ADBE Vector Trim End");
  var lin = [new KeyframeEase(0, 0.1)], i;
  for (i = 1; i <= 2; i++) { end.setTemporalEaseAtKey(i, lin, lin); end.setInterpolationTypeAtKey(i, KeyframeInterpolationType.LINEAR); }
  var pen = path({ name: "pen", x: o.x + o.points[0][0], y: o.y + o.points[0][1], closed: true, fill: C.white,
    points: [[0, 0], [12, -36], [96, -140], [120, -120], [36, -14]] });
  follow(pen, o, t0, t1);
  return [line, pen];
}
// Small data dot travelling along a path, visible only while moving.
function packet(o, color, t0, t1) {
  var d = circle({ name: "packet", x: o.x + o.points[0][0], y: o.y + o.points[0][1], d: 18, fill: color });
  follow(d, o, t0, t1); span(d, t0, t1);
  return d;
}
// Typewriter effect for a LEFT aligned text layer.
function typeIn(layer, t0, cps) {
  layer.property("Source Text").expression =
    "var n = Math.floor(Math.max(0, time - " + t0 + ") * " + (cps || 24) + "); value.toString().substr(0, n)";
  return layer;
}

// ---------- background (create FIRST, so it stays at the bottom) ----------
function background() {
  var bg = comp.layers.addSolid(hex(C.bg), "bg", W, H, 1);
  gradient(bg, C.bg, C.bg2, [0, 0], [W, H]);
  var l = comp.layers.addShape(), gc = _group(l), i;
  function line(p0, p1) {
    var sh = new Shape();
    sh.vertices = [p0, p1]; sh.inTangents = [[0, 0], [0, 0]]; sh.outTangents = [[0, 0], [0, 0]]; sh.closed = false;
    gc.addProperty("ADBE Vector Shape - Group").property("ADBE Vector Shape").setValue(sh);
  }
  for (i = 1; i < 16; i++) line([i * 120 - 960, -540], [i * 120 - 960, 540]);
  for (i = 1; i < 9; i++) line([-960, i * 120 - 540], [960, i * 120 - 540]);
  _paint(gc, { stroke: C.blue, strokeW: 1, strokeOpacity: 5 });
  l.name = "grid";
  l.property("Transform").property("Position").setValue([960, 540]);
}

// ---------- devices (return arrays of layers) ----------
function laptop(x, y, w) { // x,y = centre of the screen
  var h = w * 0.6;
  return [
    rect({ x: x, y: y, w: w, h: h, r: 24, fill: C.surface, stroke: C.line, strokeW: 10 }),
    rect({ x: x, y: y + h / 2 + 22, w: w * 1.16, h: 26, r: 13, fill: C.line })
  ];
}
function tablet(x, y, w) {
  var h = w * 0.66;
  return [
    rect({ x: x, y: y, w: w, h: h, r: 34, fill: C.surface, stroke: C.blue, strokeW: 8 }),
    circle({ x: x - w / 2 + 16, y: y, d: 8, fill: C.muted })
  ];
}
function appWindow(x, y, w, h, accent) {
  var body = rect({ x: x, y: y, w: w, h: h, r: 14, fill: C.bg2, stroke: C.line, strokeW: 3 });
  var bar = rect({ x: x, y: y - h / 2 + 22, w: w - 6, h: 40, r: 10, fill: C.line });
  var dot = circle({ x: x - w / 2 + 26, y: y - h / 2 + 22, d: 12, fill: accent });
  var l1 = rect({ x: x - w * 0.1, y: y - h * 0.08, w: w * 0.66, h: 12, r: 6, fill: accent, fillOpacity: 70 });
  var l2 = rect({ x: x - w * 0.16, y: y + h * 0.1, w: w * 0.54, h: 12, r: 6, fill: C.muted, fillOpacity: 45 });
  var l3 = rect({ x: x - w * 0.06, y: y + h * 0.28, w: w * 0.74, h: 12, r: 6, fill: C.muted, fillOpacity: 45 });
  return [body, bar, dot, l1, l2, l3];
}
// Pill with centred label. Returns [box, label].
function chip(label, x, y, color, w) {
  var box = rect({ x: x, y: y, w: w || (label.length * 17 + 56), h: 66, r: 14, fill: C.surface, stroke: color, strokeW: 2 });
  var t = text(label, { x: x, y: y + 11, size: 30, color: color, weight: "SemiBold" });
  return [box, t];
}
