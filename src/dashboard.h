#pragma once

#include <Arduino.h>

const char DASHBOARD[] PROGMEM = R"rksec(
<!doctype html>
<html lang="en">
<head>
    <meta charset="utf-8">
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <title>RK | Security Monitor</title>
    <style>
        :root {
            --ink: #16324b;
            --muted: #60778b;
            --blue: #2365b7;
            --border: #fff;
            --panel: rgba(255, 255, 255, .76);
            --green: #177351;
            --red: #b73e42;
            --amber: #976018;
        }

        * {
            box-sizing: border-box;
        }

        body {
            margin: 0;
            background:
                radial-gradient(ellipse at 7% 0%, #c7e8f4, transparent 56%),
                radial-gradient(ellipse at 100% 50%, #cfe2ff, transparent 55%),
                #edf3f9;
            color: var(--ink);
            font: 15px/1.5 -apple-system, BlinkMacSystemFont, 'Segoe UI', sans-serif;
            min-height: 100vh;
        }

        main {
            max-width: 1200px;
            margin: auto;
            padding: 28px 24px;
        }

        .glass {
            background: var(--panel);
            border: 1px solid var(--border);
            border-radius: 20px;
            box-shadow: 0 8px 30px #294a7510;
            backdrop-filter: blur(16px);
            -webkit-backdrop-filter: blur(16px);
        }

        header {
            padding: 22px;
            display: flex;
            align-items: center;
            justify-content: space-between;
            gap: 14px;
            flex-wrap: wrap;
        }

        .brand {
            display: flex;
            align-items: center;
            gap: 14px;
        }

        .logo {
            width: 48px;
            height: 48px;
            border-radius: 15px;
            background: linear-gradient(150deg, #1b539a, #2e90ca);
            color: #fff;
            display: grid;
            place-items: center;
            font-weight: 800;
            letter-spacing: 1px;
        }

        h1,
        h2,
        p {
            margin: 0;
        }

        h1 {
            font-size: 25px;
            line-height: 1.2;
        }

        h2 {
            font-size: 17px;
        }

        .eyebrow {
            font-size: 11px;
            font-weight: 700;
            letter-spacing: 1.5px;
            color: var(--blue);
            text-transform: uppercase;
        }

        .muted,
        small {
            color: var(--muted);
        }

        small {
            font-size: 12px;
        }

        .status {
            color: var(--green);
            font-size: 12px;
            font-weight: 700;
            background: #e2f4eb;
            padding: 6px 12px;
            border-radius: 99px;
        }

        .status.bad {
            background: #fae4e4;
            color: var(--red);
        }

        .status.busy {
            background: #e2ecfc;
            color: var(--blue);
        }

        button {
            border: 0;
            background: var(--blue);
            color: white;
            font: inherit;
            font-weight: 650;
            padding: 11px 16px;
            border-radius: 12px;
            cursor: pointer;
        }

        button:disabled {
            opacity: .55;
            cursor: default;
        }

        input,
        select {
            font: inherit;
            border: 1px solid #cddbe7;
            border-radius: 11px;
            padding: 10px 12px;
            background: #ffffffbb;
            color: var(--ink);
            min-width: 0;
        }

        input:focus,
        select:focus {
            outline: 2px solid #8bb4ed;
            outline-offset: 1px;
        }

        .row {
            display: flex;
            align-items: center;
            gap: 12px;
            flex-wrap: wrap;
        }

        .spread {
            justify-content: space-between;
        }

        .stats {
            display: grid;
            grid-template-columns: repeat(5, minmax(0, 1fr));
            gap: 14px;
            margin: 18px 0;
        }

        .stat {
            padding: 18px;
        }

        .stat strong {
            font-size: 29px;
            display: block;
            font-variant-numeric: tabular-nums;
        }

        .stat small {
            display: block;
        }

        .red {
            color: var(--red);
        }

        .amber {
            color: var(--amber);
        }

        .green {
            color: var(--green);
        }

        .panels {
            display: grid;
            grid-template-columns: 1.2fr 1fr;
            gap: 18px;
            margin-bottom: 18px;
        }

        .panel {
            padding: 22px;
            min-width: 0;
        }

        .sub {
            margin-top: 4px;
            font-size: 13px;
            color: var(--muted);
        }

        .chart {
            display: flex;
            align-items: end;
            gap: 5px;
            height: 160px;
            margin: 18px 0 4px;
        }

        .channel {
            flex: 1;
            min-width: 0;
            text-align: center;
            display: flex;
            flex-direction: column;
            justify-content: end;
            height: 100%;
            font-size: 10px;
        }

        .channel b {
            font-size: 11px;
            color: var(--muted);
        }

        .bar {
            background: linear-gradient(0deg, #2465af, #80b7ec);
            border-radius: 5px 5px 0 0;
            min-height: 2px;
            margin: 3px 0;
        }

        .findings {
            list-style: none;
            padding: 0;
            margin: 14px 0 0;
        }

        .findings li {
            padding: 11px 0;
            border-bottom: 1px solid #d9e4ee;
            font-size: 13px;
        }

        .findings li:last-child {
            border: 0;
        }

        .pill {
            display: inline-block;
            border-radius: 99px;
            font-size: 11px;
            font-weight: 700;
            padding: 4px 8px;
            white-space: nowrap;
        }

        .high {
            background: #fce6e6;
            color: var(--red);
        }

        .legacy {
            background: #fff0d6;
            color: var(--amber);
        }

        .modern {
            background: #e2f4eb;
            color: var(--green);
        }

        .review {
            background: #e7eef7;
            color: #536c88;
        }

        .table-wrap {
            overflow-x: auto;
            margin-top: 14px;
        }

        table {
            width: 100%;
            border-collapse: collapse;
            text-align: left;
            white-space: nowrap;
            font-size: 13px;
        }

        th {
            font-size: 11px;
            color: var(--muted);
            text-transform: uppercase;
            letter-spacing: .5px;
        }

        th,
        td {
            padding: 12px 10px;
            border-bottom: 1px solid #dce6ee;
        }

        td:first-child {
            white-space: normal;
            min-width: 135px;
            max-width: 240px;
            overflow-wrap: anywhere;
        }

        td code {
            font-size: 12px;
        }

        .track {
            height: 6px;
            width: 84px;
            background: #dce5ee;
            border-radius: 9px;
            margin-top: 4px;
            overflow: hidden;
        }

        .fill {
            height: 100%;
            border-radius: 9px;
            background: #2c8d72;
        }

        .tools {
            margin-top: 18px;
            display: grid;
            grid-template-columns: 1fr 1fr;
            gap: 18px;
        }

        .meter {
            height: 9px;
            border-radius: 20px;
            background: #dfe8ef;
            overflow: hidden;
            margin: 14px 0;
        }

        .meter div {
            height: 100%;
            background: #aaa;
            width: 0;
            transition: width .2s;
        }

        .pw {
            flex: 1;
            width: 100%;
        }

        footer {
            text-align: center;
            font-size: 12px;
            color: var(--muted);
            padding: 25px 0;
        }

        .notice {
            padding: 10px 0;
            color: var(--muted);
            font-size: 12px;
        }

        .device-number {
            font-size: 36px;
            font-weight: 700;
            color: var(--blue);
            margin-top: 12px;
        }

        @media (max-width: 800px) {
            .stats {
                grid-template-columns: repeat(2, 1fr);
            }

            .panels,
            .tools {
                grid-template-columns: 1fr;
            }

            main {
                padding: 14px;
            }

            .panel {
                padding: 16px;
            }

            h1 {
                font-size: 20px;
            }

            .stat {
                padding: 15px;
            }
        }

        @media (max-width: 420px) {
            header {
                padding: 16px;
            }

            .chart {
                gap: 3px;
            }

            .row input,
            .row select {
                flex: 1;
            }

            button {
                padding: 10px 12px;
            }
        }
    </style>
</head>
<body>
    <main>
        <header class="glass">
            <div class="brand">
                <div class="logo">RK</div>
                <div>
                    <div class="eyebrow">Wireless diagnostics</div>
                    <h1>Security Monitor</h1>
                    <small>ESP32 · 2.4 GHz · Local network</small>
                </div>
            </div>
            <div class="row">
                <span id="status" class="status busy" role="status">Connecting</span>
                <button id="scan">Scan now</button>
            </div>
        </header>

        <section class="stats">
            <div class="glass stat">
                <small>Access points found</small>
                <strong id="total">—</strong>
                <small>Latest passive scan</small>
            </div>
            <div class="glass stat">
                <small>Open / WEP</small>
                <strong class="red" id="high">—</strong>
                <small>Needs attention</small>
            </div>
            <div class="glass stat">
                <small>Legacy WPA</small>
                <strong class="amber" id="legacy">—</strong>
                <small>Review configuration</small>
            </div>
            <div class="glass stat">
                <small>WPA2 / WPA3</small>
                <strong class="green" id="modern">—</strong>
                <small>Modern advertised modes</small>
            </div>
            <div class="glass stat">
                <small>Strongest signal</small>
                <strong id="strong">—</strong>
                <small>dBm · received here</small>
            </div>
        </section>

        <div class="panels">
            <section class="glass panel">
                <h2>Channel distribution</h2>
                <p class="sub">Access point count by channel, not airtime utilization.</p>
                <div id="chart" class="chart" role="img" aria-label="Channel counts"></div>
                <small>
                    Consider channels 1, 6 and 11 for 20 MHz networks; verify actual performance before
                    changing router settings.
                </small>
            </section>
            <section class="glass panel">
                <h2>Security findings</h2>
                <p class="sub">Based on advertised authentication modes.</p>
                <ul class="findings" id="findings">
                    <li>Waiting for the first scan.</li>
                </ul>
            </section>
        </div>

        <section class="glass panel">
            <div class="row spread">
                <div>
                    <h2>Discovered access points</h2>
                    <p id="summary" class="sub">Waiting for results</p>
                </div>
                <div class="row">
                    <input
                        id="search"
                        type="search"
                        placeholder="Search SSID or BSSID"
                        aria-label="Search access points"
                    >
                    <select id="filter" aria-label="Filter by security">
                        <option value="all">All security modes</option>
                        <option value="high">Open / WEP</option>
                        <option value="legacy">Legacy</option>
                        <option value="modern">WPA2 / WPA3</option>
                        <option value="review">Other / review</option>
                    </select>
                </div>
            </div>
            <div class="table-wrap">
                <table>
                    <thead>
                        <tr>
                            <th>Network (SSID)</th>
                            <th>BSSID</th>
                            <th>Signal</th>
                            <th>Channel</th>
                            <th>Security</th>
                            <th>Assessment</th>
                        </tr>
                    </thead>
                    <tbody id="rows"></tbody>
                </table>
            </div>
            <p class="notice">
                Hidden names are not recovered. Shared names can be legitimate mesh or multi-access-point
                deployments.
            </p>
        </section>

        <div class="tools">
            <section class="glass panel">
                <h2>Password strength lab</h2>
                <p class="sub">
                    Try a sample passphrase. Evaluated locally; never sent to the ESP32.
                </p>
                <div class="row" style="margin-top: 14px">
                    <input
                        id="password"
                        class="pw"
                        type="password"
                        autocomplete="off"
                        spellcheck="false"
                        placeholder="Enter a test passphrase"
                        aria-label="Test passphrase"
                    >
                    <button id="show" type="button">Show</button>
                </div>
                <div class="meter"><div id="meter"></div></div>
                <b id="grade">Enter a sample password</b>
                <p id="advice" class="sub">
                    Prefer a long, unique passphrase. This is a heuristic, not a cracking-time estimate.
                </p>
            </section>
            <section class="glass panel">
                <h2>Our access point</h2>
                <p class="sub">Devices associated with RK_Security only.</p>
                <div class="device-number" id="clients">—</div>
                <small>Connected Wi-Fi clients</small>
                <p class="notice">
                    A client count does not identify a person or show devices on other networks.
                </p>
            </section>
        </div>

        <footer>RK Security Monitor · Defensive network diagnostics · No external services</footer>
    </main>

    <script>
        const $ = id => document.getElementById(id);
        let data = null;
        const labels = {
            high: 'Needs attention',
            legacy: 'Legacy',
            modern: 'Modern mode',
            review: 'Review'
        };

        function el(tag, text, cls) {
            const element = document.createElement(tag);
            if (text !== undefined) element.textContent = text;
            if (cls) element.className = cls;
            return element;
        }

        function renderTable() {
            if (!data) return;

            const query = $('search').value.toLowerCase();
            const filter = $('filter').value;
            const counts = new Map();

            for (const network of data.networks) {
                if (network.ssid) {
                    counts.set(network.ssid, (counts.get(network.ssid) || 0) + 1);
                }
            }

            const networks = data.networks
                .filter(network =>
                    (filter === 'all' || network.risk === filter) &&
                    (`${network.ssid} ${network.bssid}`).toLowerCase().includes(query)
                )
                .sort((a, b) => b.rssi - a.rssi);
            const fragment = document.createDocumentFragment();

            for (const network of networks) {
                const row = el('tr');
                const name = el('td', network.ssid || '(Hidden / unnamed)');

                if (network.ssid && counts.get(network.ssid) > 1) {
                    name.append(el('br'), el('small', 'Shared SSID'));
                }

                const mac = el('td');
                mac.append(el('code', network.bssid));

                const signal = el('td', network.rssi + ' dBm');
                const track = el('div', undefined, 'track');
                const fill = el('div', undefined, 'fill');
                fill.style.width = Math.max(3, Math.min(100, (network.rssi + 100) * 100 / 70)) + '%';
                fill.style.background = network.rssi >= -60
                    ? '#2c8d72'
                    : network.rssi >= -75
                        ? '#c18b36'
                        : '#c46768';
                track.append(fill);
                signal.append(track);

                const assessment = el('td');
                assessment.append(
                    el('span', labels[network.risk] || 'Review', 'pill ' + network.risk)
                );

                row.append(
                    name,
                    mac,
                    signal,
                    el('td', network.channel),
                    el('td', network.security),
                    assessment
                );
                fragment.append(row);
            }

            if (!networks.length) {
                const row = el('tr');
                const cell = el(
                    'td',
                    data.hasScan ? 'No matching access points.' : 'Waiting for first scan.'
                );
                cell.colSpan = 6;
                row.append(cell);
                fragment.append(row);
            }

            $('rows').replaceChildren(fragment);
            $('summary').textContent =
                `Showing ${networks.length} of ${data.shown} listed access points` +
                `${data.detected > data.shown ? ' (scan found ' + data.detected + '; display capped)' : ''}.`;
        }

        function render() {
            const networks = data.networks;
            const countRisk = risk => networks.filter(network => network.risk === risk).length;

            $('total').textContent = data.hasScan ? data.detected : '—';
            for (const category of ['high', 'legacy', 'modern']) {
                $(category).textContent = data.hasScan ? countRisk(category) : '—';
            }

            $('clients').textContent = data.devices;
            $('strong').textContent = networks.length
                ? Math.max(...networks.map(network => network.rssi))
                : '—';

            const channels = Array.from(
                { length: 14 },
                (_, index) => networks.filter(network => network.channel === index + 1).length
            );
            const max = Math.max(1, ...channels);
            const fragment = document.createDocumentFragment();

            channels.forEach((count, index) => {
                const item = el('div', undefined, 'channel');
                const bar = el('div', undefined, 'bar');
                bar.style.height = (count / max * 110 + 2) + 'px';
                item.append(el('b', count), bar, el('span', index + 1));
                item.title = `Channel ${index + 1}: ${count} access points`;
                fragment.append(item);
            });

            $('chart').replaceChildren(fragment);
            $('chart').setAttribute(
                'aria-label',
                channels.map((count, index) => `Channel ${index + 1}: ${count}`).join(', ')
            );

            const names = new Map();
            networks.forEach(network => {
                if (network.ssid) {
                    names.set(network.ssid, (names.get(network.ssid) || 0) + 1);
                }
            });

            const duplicateNames = [...names.values()].filter(count => count > 1).length;
            const findings = data.hasScan
                ? [
                    `${countRisk('high')} open or WEP access points. Avoid sensitive traffic on untrusted open Wi-Fi.`,
                    `${countRisk('legacy')} legacy WPA access points. For your own router, prefer WPA2-AES or WPA3.`,
                    `${duplicateNames} shared SSID names. Verify against known access points if unexpected; this alone is not evidence of an attack.`,
                    `${countRisk('review')} other authentication modes need review. Modern modes do not guarantee a secure network.`
                ]
                : ['Waiting for the first scan.'];

            $('findings').replaceChildren(...findings.map(text => el('li', text)));
            renderTable();

            $('status').textContent = data.scanning
                ? 'Scanning…'
                : data.failed
                    ? 'Scan failed'
                    : data.hasScan
                        ? 'Online · scan ready'
                        : 'Online · waiting';
            $('status').className = 'status ' +
                (data.failed ? 'bad' : data.scanning ? 'busy' : '');
            $('scan').disabled = data.scanning;
        }

        async function poll() {
            try {
                const response = await fetch('/api/networks', { cache: 'no-store' });
                if (!response.ok) throw Error('HTTP');
                data = await response.json();
                render();
            } catch (error) {
                $('status').textContent = 'Connection interrupted';
                $('status').className = 'status bad';
                $('scan').disabled = false;
            } finally {
                setTimeout(poll, 3000);
            }
        }

        $('scan').addEventListener('click', async () => {
            try {
                $('scan').disabled = true;
                const response = await fetch('/api/scan', { method: 'POST' });
                if (!response.ok) throw Error('HTTP');
            } catch (error) {
                $('status').textContent = 'Scan request failed';
                $('scan').disabled = false;
            }
        });

        $('search').addEventListener('input', renderTable);
        $('filter').addEventListener('change', renderTable);

        $('show').addEventListener('click', () => {
            const password = $('password');
            password.type = password.type === 'password' ? 'text' : 'password';
            $('show').textContent = password.type === 'password' ? 'Show' : 'Hide';
        });

        $('password').addEventListener('input', () => {
            const password = $('password').value;
            let score = 0;
            const weak =
                /^(password|qwerty|12345678|admin|letmein)/i.test(password) ||
                /^(.)\1+$/.test(password);

            if (password.length >= 8) score = 1;
            if (password.length >= 12) score = 2;
            if (password.length >= 16) score = 3;
            if (password.length >= 20) score = 4;
            if (
                password.length >= 12 &&
                /[a-z]/.test(password) &&
                /[A-Z]/.test(password) &&
                /\d/.test(password) &&
                /[^\w\s]/.test(password)
            ) {
                score = Math.min(4, score + 1);
            }
            if (weak) score = Math.min(1, score);

            $('meter').style.width = (!password ? 0 : Math.max(10, score * 25)) + '%';
            $('meter').style.background = [
                '#b73e42',
                '#b73e42',
                '#b88936',
                '#388d76',
                '#177351'
            ][score];
            $('grade').textContent = password
                ? ['Very weak', 'Weak', 'Fair', 'Stronger', 'Strong (heuristic)'][score]
                : 'Enter a sample password';
            $('advice').textContent = weak
                ? 'Avoid common or repeated patterns. Use a unique passphrase.'
                : 'Aim for a unique, long passphrase. This simple check cannot identify all common or breached passwords.';
        });

        poll();
    </script>
</body>
</html>
)rksec";
