//=========================================================
// INITIALIZE LIGHTING SYSTEM
//=========================================================
void initLighting()
{
    pinMode(LED1_PIN, OUTPUT);
    pinMode(LED2_PIN, OUTPUT);
    pinMode(LED3_PIN, OUTPUT);
    pinMode(LED4_PIN, OUTPUT);

    digitalWrite(LED1_PIN, LOW);
    digitalWrite(LED2_PIN, LOW);
    digitalWrite(LED3_PIN, LOW);
    digitalWrite(LED4_PIN, LOW);

    led1State = false;
    led2State = false;
    led3State = false;
    led4State = false;

    logMessage("SYSTEM", "Lighting Initialized");
}

//=========================================================
// TURN ON A LIGHT
//=========================================================
void lightOn(uint8_t led)
{
    switch (led)
    {
        case 1:
            digitalWrite(LED1_PIN, HIGH);
            led1State = true;
            logMessage("LIGHT", "Light 1 ON");
            break;
        case 2:
            digitalWrite(LED2_PIN, HIGH);
            led2State = true;
            logMessage("LIGHT", "Light 2 ON");
            break;
        case 3:
            digitalWrite(LED3_PIN, HIGH);
            led3State = true;
            logMessage("LIGHT", "Light 3 ON");
            break;
        case 4:
            digitalWrite(LED4_PIN, HIGH);
            led4State = true;
            logMessage("LIGHT", "Light 4 ON");
            break;
        default:
            logMessage("ERROR", "Invalid Light Number");
            break;
    }
}

//=========================================================
// TURN OFF A LIGHT
//=========================================================
void lightOff(uint8_t led)
{
    switch (led)
    {
        case 1:
            digitalWrite(LED1_PIN, LOW);
            led1State = false;
            logMessage("LIGHT", "Light 1 OFF");
            break;
        case 2:
            digitalWrite(LED2_PIN, LOW);
            led2State = false;
            logMessage("LIGHT", "Light 2 OFF");
            break;
        case 3:
            digitalWrite(LED3_PIN, LOW);
            led3State = false;
            logMessage("LIGHT", "Light 3 OFF");
            break;
        case 4:
            digitalWrite(LED4_PIN, LOW);
            led4State = false;
            logMessage("LIGHT", "Light 4 OFF");
            break;
        default:
            logMessage("ERROR", "Invalid Light Number");
            break;
    }
}

//=========================================================
// TURN ALL LIGHTS ON
//=========================================================
void allLightsOn()
{
    digitalWrite(LED1_PIN, HIGH);
    digitalWrite(LED2_PIN, HIGH);
    digitalWrite(LED3_PIN, HIGH);
    digitalWrite(LED4_PIN, HIGH);

    led1State = true;
    led2State = true;
    led3State = true;
    led4State = true;

    logMessage("LIGHT", "All Lights ON");
}
#include <Arduino.h>

//=========================================================
// TURN ALL LIGHTS OFF
//=========================================================
void allLightsOff()
{
    digitalWrite(LED1_PIN, LOW);
    digitalWrite(LED2_PIN, LOW);
    digitalWrite(LED3_PIN, LOW);
    digitalWrite(LED4_PIN, LOW);

    led1State = false;
    led2State = false;
    led3State = false;
    led4State = false;

    logMessage("LIGHT", "All Lights OFF");
}
