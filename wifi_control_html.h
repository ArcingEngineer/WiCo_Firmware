#ifndef HTML_PAGE_H
#define HTML_PAGE_H

const char wifi_control_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>WiCo Link | Dashboard</title>
    <style>
        * { margin: 0; padding: 0; box-sizing: border-box; font-family: 'Segoe UI', sans-serif; }
        body { background: #f0f2f5; color: #1a1a1a; display: flex; justify-content: center; padding: 20px; min-height: 100vh; }
        
        .container { background: white; width: 100%; max-width: 500px; padding: 2rem; border-radius: 20px; box-shadow: 0 10px 30px rgba(0,0,0,0.05); height: fit-content; }
        
        .header { text-align: center; margin-bottom: 2rem; border-bottom: 1px solid #eee; padding-bottom: 1rem; }
        .logo-svg { width: 40px; height: 40px; fill: #2196F3; vertical-align: middle; margin-right: 10px; }
        h1 { display: inline-block; font-size: 1.5rem; color: #333; vertical-align: middle; }
        
        .device-grid { display: grid; gap: 15px; }
        .device-card { background: #fafafa; border: 1px solid #eee; border-radius: 12px; padding: 15px; transition: 0.3s; display: flex; flex-direction: column; align-items: center; }
        .device-card:hover { border-color: #2196F3; transform: translateY(-2px); }
        
        .info { width: 100%; display: flex; justify-content: space-between; align-items: center; margin-bottom: 12px; }
        .name { font-weight: 600; font-size: 1rem; color: #444; }
        
        .status-pill { padding: 4px 12px; border-radius: 20px; font-size: 0.75rem; font-weight: bold; text-transform: uppercase; }
        .status-pill.on { background: #4caf50; color: white; border: 1px solid #388e3c; box-shadow: 0 2px 10px rgba(76, 175, 80, 0.3); animation: pulse 2s infinite;}
        .status-pill.off { background: #f5f5f5; color: #9e9e9e; border: 1px solid #e0e0e0; }

        .controls { display: flex; gap: 8px; width: 100%; }
        .btn { flex: 1; border: none; padding: 10px; border-radius: 8px; cursor: pointer; font-weight: 600; transition: 0.2s; font-size: 0.9rem; }
        
        .btn-on { background: #2196F3; color: white; box-shadow: 0 4px 10px rgba(33, 150, 243, 0.2); }
        .btn-off { background: #fff; color: #666; border: 1px solid #ddd; }
        
        .btn:active { transform: scale(0.95); }
        .ts { font-size: 0.65rem; color: #bbb; margin-top: 8px; width: 100%; text-align: right; }

        @media(max-width: 400px) { .container { padding: 1.2rem; } }
    </style>
</head>
<body>
    <div class="container">
        <div class="header">
            <svg class="logo-svg" viewBox="0 0 24 24"><circle cx="12" cy="18" r="2"/><path d="M4.93 10.93a10 10 0 0 1 14.14 0M7.76 13.76a6 6 0 0 1 8.48 0"/></svg>
            <h1>WiCo Link</h1>
        </div>

        <div id="grid" class="device-grid">
            </div>
    </div>

    <script>
        const MAX_DEVICES = 8;
        const deviceNames = ["Main Light", "Fan", "Plug 1", "Plug 2", "Heater", "Pump", "Aux 1", "Aux 2"];

        // Initialize UI
        const grid = document.getElementById('grid');
        for(let i=1; i<=MAX_DEVICES; i++) {
            grid.innerHTML += `
                <div class="device-card">
                    <div class="info">
                        <span class="name">${deviceNames[i-1]}</span>
                        <span id="s${i}" class="status-pill off">OFF</span>
                    </div>
                    <div class="controls">
                        <button class="btn btn-on" onclick="control(${i}, 1)">ON</button>
                        <button class="btn btn-off" onclick="control(${i}, 0)">OFF</button>
                    </div>
                    <div class="ts">Updated: <span id="t${i}">--</span></div>
                </div>`;
        }

        async function updateStatus() {
            try {
                const r = await fetch('/api/status');
                const data = await r.text();
                const states = data.split(',');
                
                states.forEach((state, i) => {
                    const id = i + 1;
                    const pill = document.getElementById('s' + id);
                    if(!pill) return;
                    
                    const isOn = (state === "1");
                    pill.className = 'status-pill ' + (isOn ? 'on' : 'off');
                    pill.innerText = isOn ? 'ON' : 'OFF';
                    document.getElementById('t' + id).innerText = new Date().toLocaleTimeString([], {hour: '2-digit', minute:'2-digit', second:'2-digit'});
                });
            } catch(e) { console.error("Sync failed"); }
        }

        async function control(d, s) {
            try {
                await fetch('/api/control', {
                    method: 'POST',
                    headers: {'Content-Type': 'application/x-www-form-urlencoded'},
                    body: `d=${d}&s=${s}`
                });
                updateStatus();
            } catch(e) { alert("Control error"); }
        }

        setInterval(updateStatus, 3000);
        updateStatus();
    </script>
</body>
</html>
)rawliteral";

#endif