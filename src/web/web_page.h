#pragma once

#include <Arduino.h>

// Single-file dashboard: polls /api/nodes every second and redraws the
// table. No external assets, so it works standalone on MotherPod's own
// AP with no internet access.
const char WEB_PAGE_HTML[] PROGMEM = R"HTML(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>MotherPod Dashboard</title>
<style>
  :root { color-scheme: dark; }
  body {
    margin: 0; padding: 24px; min-height: 100vh; box-sizing: border-box;
    background: #101b13; color: #eafaf0;
    font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, sans-serif;
  }
  h1 { font-size: 1.4rem; margin: 0 0 4px; }
  .subtitle { color: #9fc9a8; margin: 0 0 24px; font-size: 0.9rem; }
  table { width: 100%; border-collapse: collapse; max-width: 720px; }
  th, td { text-align: left; padding: 10px 14px; border-bottom: 1px solid #22392a; }
  th { color: #9fc9a8; font-weight: 600; font-size: 0.8rem; text-transform: uppercase; letter-spacing: 0.04em; }
  tr:last-child td { border-bottom: none; }
  .status { display: inline-flex; align-items: center; gap: 6px; font-size: 0.85rem; }
  .dot { width: 8px; height: 8px; border-radius: 50%; display: inline-block; }
  .dot.online { background: #4ade80; box-shadow: 0 0 6px #4ade80; }
  .dot.offline { background: #6b7280; }
  .empty { color: #6b8a72; padding: 24px 0; }
  .soil-bar { display: inline-block; width: 70px; height: 6px; background: #22392a; border-radius: 3px; overflow: hidden; vertical-align: middle; margin-right: 8px; }
  .soil-fill { height: 100%; background: #4ade80; }
</style>
</head>
<body>
  <h1>MotherPod</h1>
  <p class="subtitle">Live soil moisture relayed from LinkPod via ESP-NOW</p>
  <table id="nodeTable">
    <thead>
      <tr>
        <th>Node</th>
        <th>Soil 1</th>
        <th>Soil 2</th>
        <th>Last seen</th>
        <th>Status</th>
      </tr>
    </thead>
    <tbody id="nodeBody">
      <tr><td colspan="5" class="empty">Waiting for data...</td></tr>
    </tbody>
  </table>

<script>
function soilCell(value) {
  const pct = Math.max(0, Math.min(100, value));
  return '<span class="soil-bar"><span class="soil-fill" style="width:' + pct + '%"></span></span>' + value;
}

function agoText(ms) {
  const s = Math.floor(ms / 1000);
  if (s < 2) return "just now";
  if (s < 60) return s + "s ago";
  return Math.floor(s / 60) + "m ago";
}

async function refresh() {
  try {
    const res = await fetch('/api/nodes');
    const nodes = await res.json();
    const body = document.getElementById('nodeBody');

    if (!nodes.length) {
      body.innerHTML = '<tr><td colspan="5" class="empty">Waiting for data...</td></tr>';
      return;
    }

    nodes.sort((a, b) => a.nodeId - b.nodeId);

    body.innerHTML = nodes.map(n => `
      <tr>
        <td>#${n.nodeId}</td>
        <td>${soilCell(n.soil1)}</td>
        <td>${soilCell(n.soil2)}</td>
        <td>${agoText(n.ageMs)}</td>
        <td><span class="status"><span class="dot ${n.online ? 'online' : 'offline'}"></span>${n.online ? 'Online' : 'Offline'}</span></td>
      </tr>
    `).join('');
  } catch (e) {
    // Network hiccup -- just try again on the next tick.
  }
}

refresh();
setInterval(refresh, 1000);
</script>
</body>
</html>
)HTML";
