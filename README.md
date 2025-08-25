# esp8266-wake-on-lan-relay

Trigger Process:

1. User: send HTTP Request
2. Server: received and count + 1
3. Client: makes an HTTP request, finds that the value increased
4. Client: sends Wake On Lan Magic Packet

## Getting Started

### Client (ESP8266) Side

Open `Arduino IDE`, edit the constants and flash `esp8266-wake-on-lan-relay.ino`

### Server Side

#### Deploy on CloudFlare Workers

<p><a href="https://deploy.workers.cloudflare.com/?url=https://github.com/WoLeo-Z/esp8266-wake-on-lan-relay" target="_blank" rel="noopener"><img src="https://deploy.workers.cloudflare.com/button" alt="Deploy to Cloudflare"></a></p>

#### Deploy on server

Install `nodejs` on your server.

Download `server.js` and save it to `/opt/esp8266-wake-on-lan-relay/server.js`

Add systemd service:

`/etc/systemd/system/esp8266-wake-on-lan-relay-server.service`

```sh
[Unit]
Description=ESP8266 Wake On Lan Relay Server
After=network.target

[Service]
Type=simple
User=www-data
WorkingDirectory=/opt/esp8266-wake-on-lan-relay
ExecStart=/usr/bin/node /opt/esp8266-wake-on-lan-relay/server.js
Restart=always
RestartSec=5
Environment=NODE_ENV=production

[Install]
WantedBy=multi-user.target
```

```sh
sudo systemctl daemon-reload
sudo systemctl enable esp8266-wake-on-lan-relay-server.service
sudo systemctl start esp8266-wake-on-lan-relay-server.service
journalctl -xeu esp8266-wake-on-lan-relay-server.service
```
