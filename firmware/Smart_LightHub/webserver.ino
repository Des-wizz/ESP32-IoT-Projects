//=========================================================
// START WIFI ACCESS POINT
//=========================================================
void initWiFi()
{
    WiFi.mode(WIFI_AP);
    WiFi.softAP(WIFI_SSID, WIFI_PASSWORD);
    WiFi.setHostname(HOST_NAME);
    wifiStarted = true;

    logMessage("WIFI", "Access Point Started");
    logMessage("WIFI", WiFi.softAPIP().toString());
}

//=========================================================
// START WEB SERVER WITH BUTTON CONTROLS
//=========================================================
void initWebServer()
{
    server.on("/", []() {
        server.send(200, "text/html", generateDashboard());
    });

    server.on("/toggle1", []() { if(led1State) lightOff(1); else lightOn(1); lastCommand = "WEB: Toggle 1"; server.sendHeader("Location", "/"); server.send(303); });
    server.on("/toggle2", []() { if(led2State) lightOff(2); else lightOn(2); lastCommand = "WEB: Toggle 2"; server.sendHeader("Location", "/"); server.send(303); });
    server.on("/toggle3", []() { if(led3State) lightOff(3); else lightOn(3); lastCommand = "WEB: Toggle 3"; server.sendHeader("Location", "/"); server.send(303); });
    server.on("/toggle4", []() { if(led4State) lightOff(4); else lightOn(4); lastCommand = "WEB: Toggle 4"; server.sendHeader("Location", "/"); server.send(303); });

    server.on("/allon", []() {
        allLightsOn();
        lastCommand = "WEB: All ON";
        server.sendHeader("Location", "/");
        server.send(303);
    });

    server.on("/alloff", []() {
        allLightsOff();
        lastCommand = "WEB: All OFF";
        server.sendHeader("Location", "/");
        server.send(303);
    });

    server.begin();
    logMessage("WEB", "Web Server Started");
}

void handleClient()
{
    server.handleClient();
}

//=========================================================
// GENERATE ULTRA-BASIC HTML DASHBOARD
//=========================================================
String generateDashboard()
{
    String html = "<!DOCTYPE html><html><head><meta charset='UTF-8'>";
    html += "<meta name='viewport' content='width=device-width,initial-scale=1'>";
    html += "<title>LightHub</title></head><body style='font-family:sans-serif;margin:20px;'>";

    html += "<h1>Smart LightHub</h1>";

    // Master Controls
    html += "<p>";
    html += "<a href='/allon'><button style='padding:10px;'>Turn All ON</button></a> ";
    html += "<a href='/alloff'><button style='padding:10px;'>Turn All OFF</button></a>";
    html += "</p><hr>";

    // Individual Toggles
    html += "<p>Light 1: <b>" + String(led1State ? "ON" : "OFF") + "</b> -> <a href='/toggle1'><button>Toggle</button></a></p>";
    html += "<p>Light 2: <b>" + String(led2State ? "ON" : "OFF") + "</b> -> <a href='/toggle2'><button>Toggle</button></a></p>";
    html += "<p>Light 3: <b>" + String(led3State ? "ON" : "OFF") + "</b> -> <a href='/toggle3'><button>Toggle</button></a></p>";
    html += "<p>Light 4: <b>" + String(led4State ? "ON" : "OFF") + "</b> -> <a href='/toggle4'><button>Toggle</button></a></p>";

    html += "</body></html>";
    return html;
}
