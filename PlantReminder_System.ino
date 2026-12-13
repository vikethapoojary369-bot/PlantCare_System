
#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "Bangera Nivasa 2.O";
const char* password = "456781234";

#define SOIL_PIN 34

// Adjust after checking your sensor's raw readings
#define DRY_THRESHOLD 2500

WebServer server(80);

int rawValue = 0;
int moisture = 0;
String condition = "Checking";

const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>PlantCare</title>

<style>
body {
  font-family: Arial;
  background: #eef7ed;
  color: #23452b;
  margin: 0;
}
header {
  background: #246b3b;
  color: white;
  text-align: center;
  padding: 20px;
}
.container {
  max-width: 750px;
  margin: auto;
  padding: 15px;
}
.card {
  background: white;
  padding: 20px;
  margin: 15px 0;
  border-radius: 14px;
  box-shadow: 0 3px 10px #0001;
}
.value {
  font-size: 32px;
  font-weight: bold;
  color: #246b3b;
}
button, select {
  padding: 12px;
  border: none;
  border-radius: 8px;
  background: #246b3b;
  color: white;
  margin-top: 10px;
}
select {
  background: #edf5ed;
  color: #23452b;
  border: 1px solid #b7cdb9;
}
#reminder {
  padding: 14px;
  border-radius: 8px;
  background: #e7f4e8;
  font-weight: bold;
}
#condition {
  font-weight: bold;
}
</style>
</head>

<body>

<header>
<h1> PlantCare</h1>
<p>Smart Plant Monitoring System</p>
</header>

<div class="container">

<div class="card">
<h2> Soil Monitoring</h2>
<p>Soil Moisture</p>
<div class="value" id="moisture">--%</div>
<p>Condition: <span id="condition">Checking...</span></p>
<p>Raw Reading: <span id="raw">--</span></p>
<p id="connection">Connecting...</p>
</div>

<div class="card">
<h2> Watering Reminder</h2>
<div id="reminder">Checking soil...</div>
<button onclick="checkSoil()">Refresh Reading</button>
</div>

<div class="card">
<h2>Plant Condition Checker</h2>
<select id="plant">
<option>Rose</option>
<option>Tulsi</option>
<option>Money Plant</option>
<option>Aloe Vera</option>
<option>Tomato</option>
</select>
<button onclick="plantCheck()">Check Plant</button>
<p id="plantResult">Select a plant.</p>
</div>

<div class="card">
<h2> Plant Doctor</h2>
<select id="symptom">
<option value="yellow">Yellow leaves</option>
<option value="wilting">Wilting leaves</option>
<option value="spots">Spots on leaves</option>
<option value="dry">Dry leaf edges</option>
<option value="slow">Slow growth</option>
</select>
<button onclick="diagnose()">Get Advice</button>
<p id="doctorResult">Select a symptom.</p>
</div>

</div>

<script>
let lastCondition = "";

async function checkSoil() {
  try {
    const response = await fetch("/sensor");
    if (!response.ok) throw new Error("Sensor error");

    const data = await response.json();

    document.getElementById("moisture").innerText =
      data.moisture + "%";

    document.getElementById("condition").innerText =
      data.condition;

    document.getElementById("raw").innerText =
      data.raw;

    document.getElementById("connection").innerText =
      "ESP32 Connected";

    const reminder = document.getElementById("reminder");

    if (data.condition === "DRY") {
      reminder.innerText =
        "ALERT! Your soil is dry. Please check your plant and water it if needed!";

      reminder.style.background = "#ffe1df";

      if (lastCondition !== "DRY") {
        alert(" PlantCare Alert! Your soil is dry. Please check your plant.");
      }
    } else {
      reminder.innerText =
        " Soil moisture is sufficient. Continue monitoring your plant.";

      reminder.style.background = "#e7f4e8";
    }

    lastCondition = data.condition;

  } catch (error) {
    document.getElementById("connection").innerText =
      "ESP32 connection lost";
  }
}

function plantCheck() {
  const plant = document.getElementById("plant").value;

  const advice = {
    "Rose": "Provide sunlight and well-drained soil. Water when needed.",
    "Tulsi": "Provide sunlight and avoid waterlogging.",
    "Money Plant": "Keep in indirect light and water when the upper soil dries.",
    "Aloe Vera": "Provide bright light and allow soil to dry between watering.",
    "Tomato": "Provide sunlight and consistent watering."
  };

  document.getElementById("plantResult").innerText =
    plant + ": " + advice[plant];
}

function diagnose() {
  const symptom = document.getElementById("symptom").value;

  const advice = {
    yellow: "Yellow leaves may be caused by overwatering, underwatering or nutrient issues. Check soil moisture.",
    wilting: "Wilting may be caused by water stress, heat or root problems. Check the soil.",
    spots: "Leaf spots may be caused by disease, pests or environmental stress. Inspect the leaves.",
    dry: "Dry leaf edges may be related to irregular watering, heat or salt buildup.",
    slow: "Slow growth may be related to insufficient light, nutrients or unsuitable growing conditions."
  };

  document.getElementById("doctorResult").innerText =
    advice[symptom];
}

checkSoil();
setInterval(checkSoil, 2000);
</script>

</body>
</html>
)rawliteral";

// Read sensor
void readSoil() {
  rawValue = analogRead(SOIL_PIN);

  moisture = map(rawValue, 4095, 1800, 0, 100);
  moisture = constrain(moisture, 0, 100);

  if (rawValue >= DRY_THRESHOLD) {
    condition = "DRY";
  } else {
    condition = "WET";
  }
}

// Main website
void handleRoot() {
  server.send_P(200, "text/html", webpage);
}

// Send sensor readings
void handleSensor() {
  readSoil();

  String json = "{";
  json += "\"raw\":" + String(rawValue) + ",";
  json += "\"moisture\":" + String(moisture) + ",";
  json += "\"condition\":\"" + condition + "\"";
  json += "}";

  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);
  pinMode(SOIL_PIN, INPUT);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
  Serial.print("Website IP: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/sensor", handleSensor);

  server.begin();

  Serial.println("PlantCare Started!");
}

void loop() {
  server.handleClient();
}
