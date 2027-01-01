// 5-DOF manipulator: J1 base yaw, J2 shoulder, J3 elbow, J4 wrist pitch, J5 wrist roll.
(() => {
  const canvas = document.getElementById("robotCanvas");
  const ctx = canvas.getContext("2d");
  const $ = id => document.getElementById(id);
  const W = 440, H = 380;
  const BASE_H = 55, L1 = 115, L2 = 105, L3 = 65;   // link lengths
  const PLANE = 80;                                 // depth of the plane the cursor moves in
  const RAD = Math.PI / 180;
  const LIMIT = [[-180, 180], [0, 180], [-150, 150], [-110, 110], [-180, 180]].map(l => l.map(v => v * RAD));
  const NAMES = ["J1 Base", "J2 Shoulder", "J3 Elbow", "J4 Pitch", "J5 Roll"];
  $("joints").innerHTML = NAMES.map(n => `<span>${n}<b></b></span>`).join("");
  const readout = $("joints").querySelectorAll("b");
  const clamp = (v, a, b) => Math.max(a, Math.min(b, v));

  // Camera, slightly above the robot
  const TILT = 16 * RAD, DIST = 800, FOCAL = 690, LOOK_Y = 135;
  const cam = [0, LOOK_Y + DIST * Math.sin(TILT), DIST * Math.cos(TILT)];
  const up = [0, Math.cos(TILT), -Math.sin(TILT)];
  const fwd = [0, -Math.sin(TILT), -Math.cos(TILT)];
  function project([x, y, z]) {
    const d = [x - cam[0], y - cam[1], z - cam[2]];
    const depth = d[1] * fwd[1] + d[2] * fwd[2];
    const s = FOCAL / depth;
    return { x: W / 2 + d[0] * s, y: H / 2 - (d[1] * up[1] + d[2] * up[2]) * s, s };
  }
  // Screen point -> 3D target on the plane z = PLANE
  function unproject(sx, sy) {
    const a = (sx - W / 2) / FOCAL, b = (H / 2 - sy) / FOCAL;
    const ray = [a, fwd[1] + b * up[1], fwd[2] + b * up[2]];
    const t = (PLANE - cam[2]) / ray[2];
    return [cam[0] + ray[0] * t, Math.max(8, cam[1] + ray[1] * t), PLANE];
  }

  // Inverse kinematics
  function solve([x, y, z]) {
    const yaw = Math.atan2(x, z), r = Math.hypot(x, z), h = y - BASE_H;
    const min = 45, max = L1 + L2 - 0.5;
    const arm = (pitch) => {
      const wr = r - L3 * Math.cos(pitch), wh = h - L3 * Math.sin(pitch);
      const raw = Math.hypot(wr, wh), d = clamp(raw, min, max);
      const a = Math.atan2(wh, wr);
      const b = Math.acos(clamp((L1 * L1 + d * d - L2 * L2) / (2 * L1 * d), -1, 1));
      const q2 = a + b;                                   // elbow-up
      const q3 = Math.atan2(d * Math.sin(a) - L1 * Math.sin(q2), d * Math.cos(a) - L1 * Math.cos(q2)) - q2;
      const angles = [q2, Math.atan2(Math.sin(q3), Math.cos(q3))];
      angles.push(Math.atan2(Math.sin(pitch - q2 - angles[1]), Math.cos(pitch - q2 - angles[1])));
      const ok = raw >= min && raw <= max && angles.every((v, i) => v >= LIMIT[i + 1][0] && v <= LIMIT[i + 1][1]);
      return { ok, angles };
    };
    // Keep the tool close to 15 degrees downward, tilting only as far as needed
    const preferred = -15 * RAD;
    for (let k = 0; k <= 60; k++) {
      for (const sign of [1, -1]) {
        const result = arm(preferred + sign * k * 3 * RAD);
        if (result.ok) return [yaw, ...result.angles];
      }
    }
    const fallback = arm(Math.atan2(h, r)).angles;        // out of reach: point at it
    return [yaw, ...fallback.map((v, i) => clamp(v, ...LIMIT[i + 1]))];
  }

  const home = [120, 190, PLANE];
  let roll = 0, grip = 1, gripping = false;
  let goal = [...solve(home), 0], q = [...goal];
  let cursor = null, lastInput = 0, frame = 0;

  function line(points, width, color) {
    const p = points.map(project);
    ctx.beginPath();
    p.forEach((v, i) => i ? ctx.lineTo(v.x, v.y) : ctx.moveTo(v.x, v.y));
    ctx.lineWidth = width * p[0].s;
    ctx.strokeStyle = color;
    ctx.stroke();
  }
  function ring(radius, y, color, fill) {
    const pts = [];
    for (let a = 0; a <= 360; a += 10) pts.push([radius * Math.sin(a * RAD), y, radius * Math.cos(a * RAD)]);
    line(pts, 1.6, color);
    if (fill) { ctx.fillStyle = fill; ctx.fill(); }
  }
  function joint(point, radius, color) {
    const p = project(point);
    ctx.beginPath();
    ctx.arc(p.x, p.y, radius * p.s, 0, 2 * Math.PI);
    ctx.fillStyle = "#24272b"; ctx.fill();
    ctx.lineWidth = 3; ctx.strokeStyle = color; ctx.stroke();
  }

  function draw() {
    const [yaw, q2, q3, q4, q5] = q;
    const out = [Math.sin(yaw), 0, Math.cos(yaw)];      // direction the arm faces
    const side = [Math.cos(yaw), 0, -Math.sin(yaw)];    // sideways axis
    const step = (p, angle, len) => [p[0] + out[0] * Math.cos(angle) * len, p[1] + Math.sin(angle) * len, p[2] + out[2] * Math.cos(angle) * len];
    const shoulder = [0, BASE_H, 0];
    const elbow = step(shoulder, q2, L1);
    const wrist = step(elbow, q2 + q3, L2);
    const pitch = q2 + q3 + q4;
    const palm = step(wrist, pitch, L3 - 22);
    const tip = step(wrist, pitch, L3);
    const normal = [-out[0] * Math.sin(pitch), Math.cos(pitch), -out[2] * Math.sin(pitch)];
    const jaw = side.map((v, i) => v * Math.cos(q5) + normal[i] * Math.sin(q5));
    const offset = (p, k) => p.map((v, i) => v + jaw[i] * k);
    const open = 5 + 11 * grip;

    const dpr = window.devicePixelRatio || 1, width = canvas.clientWidth;
    if (!width) return;
    if (canvas.width !== Math.round(width * dpr)) {
      canvas.width = Math.round(width * dpr);
      canvas.height = Math.round(width * H / W * dpr);
    }
    ctx.setTransform(canvas.width / W, 0, 0, canvas.height / H, 0, 0);
    ctx.clearRect(0, 0, W, H);
    ctx.lineCap = ctx.lineJoin = "round";

    for (let v = -200; v <= 200; v += 40) {
      line([[v, 0, -200], [v, 0, 200]], 1, "#25272b");
      line([[-200, 0, v], [200, 0, v]], 1, "#25272b");
    }
    ring(70, 0, "#555c62", "#101114");
    ring(48, 16, "#969da3", "#34393f");
    line([[0, 17, 0], [48 * out[0], 17, 48 * out[2]]], 4, "#afe3c0");   // shows base rotation
    line([[0, 16, 0], shoulder], 38, "#565d64");

    const link = (a, b, w) => {
      line([a, b], w, "#4a5158");
      line([a, b], w * 0.62, "#80888f");
      line([a, b], w * 0.14, "#c9ced2");
    };
    link(shoulder, elbow, 28);
    joint(shoulder, 19, "#afe3c0");
    link(elbow, wrist, 21);
    joint(elbow, 15, "#ee92c2");
    link(wrist, palm, 13);
    joint(wrist, 11, "#afe3c0");
    line([offset(palm, -open), offset(palm, open)], 8, "#b4bbc0");
    for (const k of [-open, open]) line([offset(palm, k), offset(tip, k * 0.7)], 5, "#ee92c2");

    const deg = [yaw, q2, q3, q4, q5].map(v => Math.round(v / RAD));
    deg.forEach((v, i) => { readout[i].textContent = v + "°"; });
    const t = project(tip);
    canvas.dataset.tip = `${t.x},${t.y}`;
  }

  function animate() {
    let moving = false;
    q = q.map((a, i) => {
      const diff = goal[i] - a;
      if (Math.abs(diff) > 0.002) moving = true;
      return a + diff * 0.25;
    });
    const wanted = gripping ? 0 : 1;
    if (Math.abs(wanted - grip) > 0.01) moving = true;
    grip += (wanted - grip) * 0.25;
    draw();
    frame = moving ? requestAnimationFrame(animate) : 0;
  }
  const wake = () => { if (!frame) frame = requestAnimationFrame(animate); };
  function moveTo(target) { goal = [...solve(target), roll]; wake(); }

  function follow() {
    if (!cursor) return;
    const box = canvas.getBoundingClientRect();
    moveTo(unproject((cursor.x - box.left) / box.width * W, (cursor.y - box.top) / box.height * H));
  }
  function onPointer(event) {
    cursor = { x: event.clientX, y: event.clientY };
    lastInput = Date.now();
    follow();
  }
  addEventListener("pointermove", onPointer);
  addEventListener("pointerdown", event => { gripping = true; onPointer(event); wake(); });
  for (const type of ["pointerup", "pointercancel", "blur"]) addEventListener(type, () => { gripping = false; wake(); });
  canvas.addEventListener("wheel", event => {
    event.preventDefault();
    roll = clamp(roll + Math.sign(event.deltaY) * 15 * RAD, ...LIMIT[4]);
    goal[4] = roll; wake();
  }, { passive: false });
  addEventListener("scroll", follow, { passive: true });
  addEventListener("resize", draw);
  document.documentElement.addEventListener("pointerleave", event => {
    if (event.pointerType === "touch") return;
    cursor = null;
    moveTo(home);
  });
  draw();

  // Touch screens have no cursor, so the arm moves by itself.
  const touch = matchMedia("(hover: none)").matches;
  if (touch) $("robotHint").textContent = "TAP TO AIM THE ARM";
  if (touch && !matchMedia("(prefers-reduced-motion: reduce)").matches) {
    const points = [home, [-130, 170, PLANE], [20, 260, PLANE], [160, 60, PLANE]];
    let n = 0;
    setInterval(() => {
      if (Date.now() - lastInput < 5000) return;
      cursor = null;
      moveTo(points[++n % points.length]);
    }, 1800);
  }
})();

// Click a project photo to see it large; click again (or press Esc) to close
(() => {
  const viewer = document.createElement("dialog");
  viewer.className = "viewer";
  const big = viewer.appendChild(document.createElement("img"));
  document.body.appendChild(viewer);
  viewer.addEventListener("click", () => viewer.close());
  document.querySelectorAll(".photos img").forEach(photo => photo.addEventListener("click", () => {
    big.src = photo.src;
    big.alt = photo.alt;
    viewer.showModal();
  }));
})();
