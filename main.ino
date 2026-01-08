<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>IoT LDR + LED Control Dashboard</title>
    <meta name="description" content="Control and monitor ESP32 IoT LDR sensor and LED system">
    <link rel="manifest" href="manifest.json">
    <link rel="icon" type="image/svg+xml" href="favicon.svg">
    <link rel="apple-touch-icon" href="apple-touch-icon.png">
    <meta name="theme-color" content="#2563eb">
    <style>
        * {
            margin: 0;
            padding: 0;
            box-sizing: border-box;
        }

        :root {
            --primary: #2563eb;
            --primary-dark: #1d4ed8;
            --success: #16a34a;
            --danger: #dc2626;
            --warning: #f59e0b;
            --dark: #1f2937;
            --light: #f3f4f6;
            --white: #ffffff;
            --shadow: 0 4px 6px -1px rgba(0, 0, 0, 0.1);
            --shadow-lg: 0 10px 15px -3px rgba(0, 0, 0, 0.1);
        }

        body {
            font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', Roboto, sans-serif;
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            min-height: 100vh;
            color: var(--dark);
            line-height: 1.6;
        }

        .container {
            max-width: 1200px;
            margin: 0 auto;
            padding: 20px;
        }

        header {
            background: var(--white);
            border-radius: 12px;
            padding: 24px;
            margin-bottom: 24px;
            box-shadow: var(--shadow-lg);
            text-align: center;
        }

        h1 {
            color: var(--primary);
            font-size: 2rem;
            margin-bottom: 8px;
            font-weight: 700;
        }

        .subtitle {
            color: #6b7280;
            font-size: 1rem;
        }

        .dashboard {
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(300px, 1fr));
            gap: 24px;
            margin-bottom: 24px;
        }

        .card {
            background: var(--white);
            border-radius: 12px;
            padding: 24px;
            box-shadow: var(--shadow-lg);
            transition: transform 0.2s, box-shadow 0.2s;
        }

        .card:hover {
            transform: translateY(-2px);
            box-shadow: 0 20px 25px -5px rgba(0, 0, 0, 0.1);
        }

        .card-title {
            font-size: 1.25rem;
            font-weight: 600;
            margin-bottom: 16px;
            color: var(--dark);
            display: flex;
            align-items: center;
            gap: 8px;
        }

        .status-badge {
            display: inline-block;
            padding: 4px 12px;
            border-radius: 20px;
            font-size: 0.875rem;
            font-weight: 600;
            text-transform: uppercase;
        }

        .status-light {
            background: #fef3c7;
            color: #92400e;
        }

        .status-dark {
            background: #1f2937;
            color: #f9fafb;
        }

        .status-transition {
            background: #ddd6fe;
            color: #5b21b6;
        }

        .status-on {
            background: #dcfce7;
            color: #166534;
        }

        .status-off {
            background: #fee2e2;
            color: #991b1b;
        }

        .status-blinking {
            background: #fef3c7;
            color: #92400e;
            animation: pulse 1s infinite;
        }

        @keyframes pulse {
            0%, 100% { opacity: 1; }
            50% { opacity: 0.7; }
        }

        .value-display {
            font-size: 2.5rem;
            font-weight: 700;
            color: var(--primary);
            margin: 16px 0;
        }

        .controls {
            background: var(--white);
            border-radius: 12px;
            padding: 24px;
            box-shadow: var(--shadow-lg);
        }

        .button-group {
            display: flex;
            gap: 12px;
            flex-wrap: wrap;
            margin-bottom: 20px;
        }

        .btn {
            padding: 12px 24px;
            border: none;
            border-radius: 8px;
            font-size: 1rem;
            font-weight: 600;
            cursor: pointer;
            transition: all 0.2s;
            flex: 1;
            min-width: 120px;
        }

        .btn:hover {
            transform: translateY(-1px);
            box-shadow: var(--shadow);
        }

        .btn:active {
            transform: translateY(0);
        }

        .btn-primary {
            background: var(--primary);
            color: var(--white);
        }

        .btn-primary:hover {
            background: var(--primary-dark);
        }

        .btn-success {
            background: var(--success);
            color: var(--white);
        }

        .btn-danger {
            background: var(--danger);
            color: var(--white);
        }

        .btn-secondary {
            background: #6b7280;
            color: var(--white);
        }

        .btn.active {
            background: var(--primary);
            color: var(--white);
        }

        .mode-toggle {
            display: flex;
            background: var(--light);
            border-radius: 8px;
            padding: 4px;
            margin-bottom: 20px;
        }

        .mode-btn {
            flex: 1;
            padding: 12px;
            border: none;
            background: transparent;
            border-radius: 6px;
            font-weight: 600;
            cursor: pointer;
            transition: all 0.2s;
        }

        .mode-btn.active {
            background: var(--white);
            box-shadow: var(--shadow);
        }

        .connection-status {
            display: flex;
            align-items: center;
            gap: 8px;
            padding: 8px 16px;
            border-radius: 20px;
            font-size: 0.875rem;
            font-weight: 600;
            margin-bottom: 16px;
        }

        .connection-online {
            background: #dcfce7;
            color: #166534;
        }

        .connection-offline {
            background: #fee2e2;
            color: #991b1b;
        }

        .status-indicator {
            width: 8px;
            height: 8px;
            border-radius: 50%;
            background: currentColor;
            animation: pulse 2s infinite;
        }

        .last-update {
            font-size: 0.875rem;
            color: #6b7280;
            margin-top: 12px;
        }

        .icon {
            width: 24px;
            height: 24px;
            display: inline-block;
            vertical-align: middle;
        }

        @media (max-width: 768px) {
            .container {
                padding: 12px;
            }

            h1 {
                font-size: 1.5rem;
            }

            .dashboard {
                grid-template-columns: 1fr;
                gap: 16px;
            }

            .button-group {
                flex-direction: column;
            }

            .btn {
                min-width: auto;
            }
        }

        .loading {
            display: inline-block;
            width: 20px;
            height: 20px;
            border: 3px solid var(--light);
            border-top-color: var(--primary);
            border-radius: 50%;
            animation: spin 1s linear infinite;
        }

        @keyframes spin {
            to { transform: rotate(360deg); }
        }

        .error-message {
            background: #fee2e2;
            color: #991b1b;
            padding: 12px;
            border-radius: 8px;
            margin-bottom: 16px;
            display: none;
        }

        .success-message {
            background: #dcfce7;
            color: #166534;
            padding: 12px;
            border-radius: 8px;
            margin-bottom: 16px;
            display: none;
        }
    </style>
</head>
<body>
    <div class="container">
        <header>
            <h1>🏠 IoT Control Dashboard</h1>
            <p class="subtitle">ESP32 LDR Sensor & LED Control System</p>
        </header>

        <div class="error-message" id="errorMessage"></div>
        <div class="success-message" id="successMessage"></div>

        <div class="dashboard">
            <div class="card">
                <h2 class="card-title">
                    <span class="icon">💡</span>
                    Light Sensor
                </h2>
                <div class="value-display" id="ldrValue">--</div>
                <div class="status-badge status-light" id="ldrStatus">Waiting...</div>
                <div class="last-update" id="ldrLastUpdate">No data received</div>
            </div>

            <div class="card">
                <h2 class="card-title">
                    <span class="icon">🔦</span>
                    LED Status
                </h2>
                <div class="status-badge status-off" id="ledStatus">OFF</div>
                <div class="last-update" id="ledLastUpdate">No data received</div>
            </div>

            <div class="card">
                <h2 class="card-title">
                    <span class="icon">🌐</span>
                    ThingSpeak Status
                </h2>
                <div class="status-badge status-light" id="modeStatus">MANUAL</div>
                <div class="last-update" id="modeLastUpdate">Connected to ThingSpeak</div>
            </div>
        </div>

        <div class="controls">
            <h2 class="card-title">
                <span class="icon">🎮</span>
                Manual Controls
            </h2>

            <div class="connection-status connection-offline" id="connectionStatus">
                <span class="status-indicator"></span>
                <span id="connectionText">Offline</span>
            </div>

            <div class="mode-toggle">
                <button class="mode-btn active" disabled>
                    🤖 ThingSpeak Mode
                </button>
                <button class="mode-btn" disabled>
                    ✋ Manual Control
                </button>
            </div>

            <div class="button-group">
                <button class="btn btn-success" id="ledOnBtn" onclick="setLED(true)" disabled>
                    💡 LED ON
                </button>
                <button class="btn btn-danger" id="ledOffBtn" onclick="setLED(false)" disabled>
                    🔦 LED OFF
                </button>
            </div>

            <div class="button-group">
                <button class="btn btn-primary" onclick="refreshData()">
                    🔄 Refresh Data
                </button>
                <button class="btn btn-secondary" onclick="toggleAutoRefresh()">
                    ⏱️ Auto Refresh: <span id="autoRefreshStatus">ON</span>
                </button>
            </div>
        </div>
    </div>

    <script>
        // ThingSpeak Configuration - REPLACE WITH YOUR ACTUAL KEYS
        const THINGSPEAK_API_KEY = "ABCDEF123456";  // Replace with your Write API Key
        const THINGSPEAK_CHANNEL_ID = "1234567";  // Replace with your Channel ID
        const THINGSPEAK_READ_API_KEY = "GHIJKL789012";  // Replace with your Read API Key
        
        let autoRefresh = true;
        let refreshInterval;
        let isManualMode = false;

        // Initialize
        document.addEventListener('DOMContentLoaded', function() {
            startAutoRefresh();
            refreshData();
            registerServiceWorker();
        });

        // Service Worker Registration
        async function registerServiceWorker() {
            if ('serviceWorker' in navigator) {
                try {
                    const registration = await navigator.serviceWorker.register('/sw.js');
                    console.log('Service Worker registered:', registration);
                } catch (error) {
                    console.log('Service Worker registration failed:', error);
                }
            }
        }

        // ThingSpeak API Functions
        async function fetchStatus() {
            try {
                // Read latest data from ThingSpeak
                const response = await fetch(`https://api.thingspeak.com/channels/${THINGSPEAK_CHANNEL_ID}/feeds/last.json`);
                if (!response.ok) throw new Error('Network response was not ok');
                const data = await response.json();
                
                // Convert ThingSpeak data to our format
                return {
                    ldrValue: parseInt(data.field1) || 0,
                    ledState: data.field2 === "1",
                    mode: 'MANUAL', // Default to manual for ThingSpeak
                    lastUpdate: data.created_at,
                    ldrStatus: getLDRStatus(parseInt(data.field1) || 0),
                    ledStatus: data.field2 === "1" ? "ON" : "OFF"
                };
            } catch (error) {
                console.error('Error fetching from ThingSpeak:', error);
                throw error;
            }
        }

        async function sendLEDCommand(state, successMessage) {
            try {
                // Send LED control to ThingSpeak (field2)
                const response = await fetch(`https://api.thingspeak.com/update?api_key=${THINGSPEAK_API_KEY}&field2=${state ? 1 : 0}`);
                
                if (!response.ok) throw new Error('Command failed');
                
                showSuccess(successMessage);
                // Wait a moment for ThingSpeak to update, then refresh
                setTimeout(() => refreshData(), 2000);
                return { success: true };
            } catch (error) {
                console.error('Error sending LED command:', error);
                showError('Failed to send command');
                throw error;
            }
        }

        // Data Update Functions
        async function getLDRStatus(ldrValue) {
            if (ldrValue < 1500) return 'DARK';
            if (ldrValue > 2500) return 'LIGHT';
            return 'TRANSITION';
        }

        async function refreshData() {
            try {
                const data = await fetchStatus();
                updateUI(data);
                updateConnectionStatus(true);
            } catch (error) {
                updateConnectionStatus(false);
                showError('Failed to fetch data from ThingSpeak');
            }
        }

        function updateUI(data) {
            // Update LDR value and status
            const ldrValue = document.getElementById('ldrValue');
            const ldrStatus = document.getElementById('ldrStatus');
            const ldrLastUpdate = document.getElementById('ldrLastUpdate');
            
            ldrValue.textContent = data.ldrValue || '--';
            
            // Update LDR status badge
            ldrStatus.className = 'status-badge';
            if (data.ldrStatus === 'LIGHT') {
                ldrStatus.classList.add('status-light');
                ldrStatus.textContent = '☀️ Light';
            } else if (data.ldrStatus === 'DARK') {
                ldrStatus.classList.add('status-dark');
                ldrStatus.textContent = '🌙 Dark';
            } else {
                ldrStatus.classList.add('status-transition');
                ldrStatus.textContent = '🌓 Transition';
            }
            
            ldrLastUpdate.textContent = data.lastUpdate ? 
                `Last update: ${new Date(data.lastUpdate).toLocaleTimeString()}` : 
                'No data received';

            // Update LED status
            const ledStatus = document.getElementById('ledStatus');
            const ledLastUpdate = document.getElementById('ledLastUpdate');
            
            ledStatus.className = 'status-badge';
            if (data.ledStatus === 'ON') {
                ledStatus.classList.add('status-on');
                ledStatus.textContent = '💡 ON';
            } else {
                ledStatus.classList.add('status-off');
                ledStatus.textContent = '🔦 OFF';
            }
            
            ledLastUpdate.textContent = data.lastUpdate ? 
                `Last update: ${new Date(data.lastUpdate).toLocaleTimeString()}` : 
                'No data received';

            // ThingSpeak mode - always show manual
            const modeStatus = document.getElementById('modeStatus');
            const modeLastUpdate = document.getElementById('modeLastUpdate');
            
            modeStatus.className = 'status-badge status-light';
            modeStatus.textContent = '🌐 ThingSpeak';
            modeLastUpdate.textContent = data.lastUpdate ? 
                `Last update: ${new Date(data.lastUpdate).toLocaleTimeString()}` : 
                'Connected to ThingSpeak';

            // Update control buttons
            updateControlButtons();
        }

        function updateControlButtons() {
            const ledOnBtn = document.getElementById('ledOnBtn');
            const ledOffBtn = document.getElementById('ledOffBtn');
            
            // ThingSpeak mode - always enable LED controls
            ledOnBtn.disabled = false;
            ledOffBtn.disabled = false;
        }

        function updateConnectionStatus(isOnline) {
            const connectionStatus = document.getElementById('connectionStatus');
            const connectionText = document.getElementById('connectionText');
            
            if (isOnline) {
                connectionStatus.className = 'connection-status connection-online';
                connectionText.textContent = 'Connected to ThingSpeak';
            } else {
                connectionStatus.className = 'connection-status connection-offline';
                connectionText.textContent = 'ThingSpeak Offline';
            }
        }

        // Control Functions for ThingSpeak
        async function setLED(state) {
            const message = state ? 'LED turned ON' : 'LED turned OFF';
            await sendLEDCommand(state, message);
        }

        // Mode switching not available with ThingSpeak (always manual)
        async function setMode(mode) {
            showInfo('Mode switching not available with ThingSpeak - always manual mode');
        }

        function toggleAutoRefresh() {
            autoRefresh = !autoRefresh;
            const autoRefreshStatus = document.getElementById('autoRefreshStatus');
            
            if (autoRefresh) {
                startAutoRefresh();
                autoRefreshStatus.textContent = 'ON';
            } else {
                stopAutoRefresh();
                autoRefreshStatus.textContent = 'OFF';
            }
        }

        function startAutoRefresh() {
            if (refreshInterval) clearInterval(refreshInterval);
            refreshInterval = setInterval(refreshData, 2000);
        }

        function stopAutoRefresh() {
            if (refreshInterval) {
                clearInterval(refreshInterval);
                refreshInterval = null;
            }
        }

        // Message Functions
        function showError(message) {
            const errorElement = document.getElementById('errorMessage');
            errorElement.textContent = message;
            errorElement.style.display = 'block';
            setTimeout(() => {
                errorElement.style.display = 'none';
            }, 5000);
        }

        function showSuccess(message) {
            const successElement = document.getElementById('successMessage');
            successElement.textContent = message;
            successElement.style.display = 'block';
            setTimeout(() => {
                successElement.style.display = 'none';
            }, 3000);
        }

        function showInfo(message) {
            const infoElement = document.getElementById('successMessage');
            infoElement.textContent = message;
            infoElement.style.display = 'block';
            infoElement.style.background = '#e0f2fe'; // Light blue for info
            setTimeout(() => {
                infoElement.style.display = 'none';
                infoElement.style.background = '#dcfce7'; // Reset to green
            }, 4000);
        }

        // Cleanup on page unload
        window.addEventListener('beforeunload', () => {
            stopAutoRefresh();
        });
    </script>
</body>
</html>
