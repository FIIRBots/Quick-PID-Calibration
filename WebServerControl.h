#ifndef WEBSERVER_CONTROL_H
#define WEBSERVER_CONTROL_H

#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "Inginer S.Cula";
const char* password = "robotcula123";

WebServer server(80);

// External variables (declared in main file)
extern bool robot_state;
extern double KP, KD, KI;
extern int setBaseSpeed;
extern int MAX_OUTPUT;
extern int edge_case_1, edge_case_2;

const char* htmlPage = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Line Follower Control</title>

    <style>
        body {
            font-family: Arial, sans-serif;
            max-width: 600px;
            margin: 50px auto;
            padding: 20px;
            background-color: #f0f0f0;
        }
        .container {
            background-color: white;
            padding: 30px;
            border-radius: 10px;
            box-shadow: 0 2px 10px rgba(0,0,0,0.1);
        }
        h1 {
            color: #333;
            text-align: center;
        }
        .control-group {
            margin: 20px 0;
            padding: 15px;
            background-color: #f9f9f9;
            border-radius: 5px;
        }
        label {
            display: block;
            margin-bottom: 5px;
            font-weight: bold;
            color: #555;
        }
        input[type="number"] {
            width: 100%;
            padding: 10px;
            margin-bottom: 10px;
            border: 1px solid #ddd;
            border-radius: 4px;
            box-sizing: border-box;
        }
        button {
            width: 100%;
            padding: 15px;
            margin: 10px 0;
            border: none;
            border-radius: 5px;
            font-size: 16px;
            cursor: pointer;
            transition: background-color 0.3s;
        }
        .start-btn {
            background-color: #4CAF50;
            color: white;
        }
        .start-btn:hover {
            background-color: #45a049;
        }
        .stop-btn {
            background-color: #f44336;
            color: white;
        }
        .stop-btn:hover {
            background-color: #da190b;
        }
        .update-btn {
            background-color: #2196F3;
            color: white;
        }
        .update-btn:hover {
            background-color: #0b7dda;
        }
        .status {
            text-align: center;
            padding: 10px;
            margin: 15px 0;
            border-radius: 5px;
            font-weight: bold;
        }
        .status-running {
            background-color: #d4edda;
            color: #155724;
        }
        .status-stopped {
            background-color: #f8d7da;
            color: #721c24;
        }
        .current-values {
            background-color: #e7f3ff;
            padding: 15px;
            border-radius: 5px;
            margin: 15px 0;
        }
        .current-values p {
            margin: 5px 0;
            color: #333;
        }
    </style>
</head>

<body>
    <div class="container">
        <h1>Line Follower Control</h1>

        <div id="status" class="status status-stopped">
            Status: STOPPED
        </div>

        <div class="current-values">
            <h3>Speed Values</h3>
            <p>Speed: <span id="current-baseSpeed">30</span></p>
            <p>MaxOutput: <span id="current-maxOutput">30</span></p>

            <h3>PID Values:</h3>
            <p>KP: <span id="current-kp">0.01</span></p>
            <p>KI: <span id="current-ki">0.0005</span></p>
            <p>KD: <span id="current-kd">0.19</span></p>

            <h3>Edge Cases</h3>
            <p>Edge Case 1: <span id="current-edge1">0</span></p>
            <p>Edge Case 2: <span id="current-edge2">0</span></p>
        </div>

        <div class="control-group">
            <h3>Robot Control</h3>
            <button class="start-btn" onclick="startRobot()">START</button>
            <button class="stop-btn" onclick="stopRobot()">STOP</button>
        </div>

        <div class="control-group">
            <h3>Speed</h3>
            <label for="baseSpeed">BaseSpeed:</label>
            <input type="number" id="baseSpeed" step="1" value="30">

            <label for="maxOutput">MaxOutput:</label>
            <input type="number" id="maxOutput" step="1" value="30">

            <h3>Setări PID</h3>
            <label for="kp">KP (Proportional):</label>
            <input type="number" id="kp" step="0.0001" value="0.01">
            
            <label for="kd">KD (Derivative):</label>
            <input type="number" id="kd" step="0.0001" value="0.19">

            <label for="ki">KI (Integral):</label>
            <input type="number" id="ki" step="0.0001" value="0.0005">
            
        </div>

        <div class="control-group">
            <h3>Edge Cases</h3>
            <label for="edge_case_1">Edge Case 1:</label>
            <input type="number" id="edge_case_1" step="1" value="0">

            <label for="edge_case_2">Edge Case 2:</label>
            <input type="number" id="edge_case_2" step="1" value="0">
        </div>

        <button class="update-btn" onclick="updateParameters()">Update</button>
    </div>

    <script>
        function updateStatus() {
            fetch('/status')
                .then(response => response.json())
                .then(data => {
                    const statusDiv = document.getElementById('status');
                    if(data.running) {
                        statusDiv.className = 'status status-running';
                        statusDiv.textContent = 'Status: RUNNING';
                    } else {
                        statusDiv.className = 'status status-stopped';
                        statusDiv.textContent = 'Status: STOPPED';
                    }
                    document.getElementById('current-kp').textContent = data.kp;
                    document.getElementById('current-ki').textContent = data.ki;
                    document.getElementById('current-kd').textContent = data.kd;
                    document.getElementById('current-baseSpeed').textContent = data.baseSpeed;
                    document.getElementById('current-maxOutput').textContent = data.maxOutput;
                    document.getElementById('current-edge1').textContent = data.edge_case_1;
                    document.getElementById('current-edge2').textContent = data.edge_case_2;
                });
        }

        function startRobot() {
            fetch('/start')
                .then(() => updateStatus());
        }

        function stopRobot() {
            fetch('/stop')
                .then(() => updateStatus());
        }

        function updateParameters() {
            const kp = document.getElementById('kp').value;
            const ki = document.getElementById('ki').value;
            const kd = document.getElementById('kd').value;
            const baseSpeed = document.getElementById('baseSpeed').value;
            const maxOutput = document.getElementById('maxOutput').value;
            const edge1 = document.getElementById('edge_case_1').value;
            const edge2 = document.getElementById('edge_case_2').value;

            fetch('/updateParameters?kp=' + kp +
                  '&ki=' + ki +
                  '&kd=' + kd +
                  '&baseSpeed=' + baseSpeed +
                  '&maxOutput=' + maxOutput +
                  '&edge_case_1=' + edge1 +
                  '&edge_case_2=' + edge2)
                .then(() => updateStatus());
        }

        setInterval(updateStatus, 10000);
        updateStatus();
    </script>
</body>
</html>
)rawliteral";

void handleRoot() {
  server.send(200, "text/html", htmlPage);
}

void handleStart() {
  robot_state = true;
  server.send(200, "text/plain", "OK");
}

void handleStop() {
  robot_state = false;
  server.send(200, "text/plain", "OK");
}

void handleUpdateParameters() {
  if (server.hasArg("kp")) KP = server.arg("kp").toDouble();
  if (server.hasArg("ki")) KI = server.arg("ki").toDouble();
  if (server.hasArg("kd")) KD = server.arg("kd").toDouble();

  if (server.hasArg("baseSpeed")) setBaseSpeed = server.arg("baseSpeed").toInt();
  if (server.hasArg("maxOutput")) MAX_OUTPUT = server.arg("maxOutput").toInt();

  if (server.hasArg("edge_case_1")) edge_case_1 = server.arg("edge_case_1").toInt();
  if (server.hasArg("edge_case_2")) edge_case_2 = server.arg("edge_case_2").toInt();

  server.send(200, "text/plain", "OK");
}

void handleStatus() {
  String json = "{";
  json += "\"running\":" + String(robot_state ? "true" : "false") + ",";
  json += "\"kp\":" + String(KP, 6) + ",";
  json += "\"ki\":" + String(KI, 6) + ",";
  json += "\"kd\":" + String(KD, 6) + ",";
  json += "\"baseSpeed\":" + String(setBaseSpeed) + ",";
  json += "\"maxOutput\":" + String(MAX_OUTPUT) + ",";
  json += "\"edge_case_1\":" + String(edge_case_1) + ",";
  json += "\"edge_case_2\":" + String(edge_case_2);
  json += "}";

  server.send(200, "application/json", json);
}

void setupWebServer() {
  Serial.println("Configurare WiFi Access Point...");
  WiFi.softAP(ssid, password);

  IPAddress IP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(IP);

  server.on("/", handleRoot);
  server.on("/start", handleStart);
  server.on("/stop", handleStop);
  server.on("/updateParameters", handleUpdateParameters);
  server.on("/status", handleStatus);

  server.begin();
  Serial.println("Server web pornit!");
  Serial.println("Conectează-te la: " + String(ssid));
  Serial.println("Parola: " + String(password));
  Serial.println("Apoi intră pe: http://" + IP.toString());
}

void handleWebServer() {
  server.handleClient();
}

#endif
