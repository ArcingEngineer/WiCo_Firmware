#ifndef WIFI_CONFIG_HTML_H
#define WIFI_CONFIG_HTML_H

const char wifi_config_html[] PROGMEM = R"=====(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>WiCo Link | Setup</title>
    <style>
        body { font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif; background: #f0f2f5; display: flex; justify-content: center; align-items: center; height: 100vh; margin: 0; }
        .card { background: white; padding: 2.5rem; border-radius: 16px; box-shadow: 0 10px 30px rgba(0,0,0,0.08); width: 100%; max-width: 360px; text-align: center; }
        .logo-svg { width: 64px; height: 64px; margin-bottom: 1rem; fill: #2196F3; }
        h2 { color: #1a1a1a; margin: 0; font-size: 1.5rem; font-weight: 600; }
        p { color: #666; font-size: 0.9rem; margin: 0.5rem 0 2rem 0; }
        .input-group { text-align: left; margin-bottom: 1.2rem; }
        label { display: block; margin-bottom: 0.4rem; color: #444; font-size: 0.8rem; font-weight: 600; text-transform: uppercase; letter-spacing: 0.5px; }
        input { width: 100%; padding: 12px; border: 2px solid #e1e4e8; border-radius: 8px; box-sizing: border-box; font-size: 1rem; transition: all 0.2s; }
        input:focus { outline: none; border-color: #2196F3; background: #f8fbff; }
        button { width: 100%; background: #2196F3; color: white; border: none; padding: 14px; border-radius: 8px; font-size: 1rem; font-weight: 600; cursor: pointer; margin-top: 1rem; box-shadow: 0 4px 12px rgba(33, 150, 243, 0.3); transition: all 0.2s; }
        button:hover { background: #1976D2; transform: translateY(-1px); }
        button:active { transform: translateY(0); }
        .footer { margin-top: 2rem; font-size: 0.7rem; color: #adb5bd; border-top: 1px solid #eee; padding-top: 1rem; }
    </style>
</head>
<body>
    <div class="card">
        <svg class="logo-svg" viewBox="0 0 24 24" xmlns="http://www.w3.org/2000/svg">
            <path d="M12 21l-1.45-1.45C5.4 14.73 2 11.63 2 7.5 2 4.42 4.42 2 7.5 2c1.74 0 3.41.81 4.5 2.09C13.09 2.81 14.76 2 16.5 2 19.58 2 22 4.42 22 7.5c0 4.13-3.4 7.23-8.55 12.05L12 21z" style="display:none;"/>
            <circle cx="12" cy="18" r="2"/>
            <path d="M4.93 10.93a10 10 0 0 1 14.14 0M7.76 13.76a6 6 0 0 1 8.48 0"/>
        </svg>
        
        <h2>WiCo Link</h2>
        <p>Master Configuration Mode</p>

        <form method="POST" action="/save">
            <div class="input-group">
                <label>Network SSID</label>
                <input name="s" type="text" placeholder="WiFi Name" required maxlength="32">
            </div>
            <div class="input-group">
                <label>Password</label>
                <input name="p" type="password" placeholder="••••••••" required maxlength="64">
            </div>
            <button type="submit">Save Credentials</button>
        </form>
        
        <div class="footer">
            WiCo v1.0 | Device will reboot to Slave Mode
        </div>
    </div>
</body>
</html>
)=====";

#endif