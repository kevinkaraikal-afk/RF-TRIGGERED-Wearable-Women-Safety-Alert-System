void sendSMS(char *message, char *number);
void getLocation(void);

void main()
{
    /* Place your initialization/startup code here (e.g. MyInst_Start()) */
    RF_RX_Start();
    GPS_Start();
    GSM_Start();
    LCD_Start();
    
    for(;;)
    {
        if(RF_RX_GetData() == 0x1234) // Example data
        {
            // Get location
            getLocation();
            // Send SMS with location
            sendSMS("Emergency! Location: ", "1234567890");
        }
    }
}

void sendSMS(char *message, char *number)
{
    char cmd[100];
    sprintf(cmd, "AT+CMGF=1\r");
    GSM_Send(cmd);
    CyDelay(100);
    sprintf(cmd, "AT+CMGS=\"%s\"\r", number);
    GSM_Send(cmd);
    CyDelay(100);
    GSM_Send(message);
    CyDelay(100);
    GSM_Send("\x1A"); // Ctrl+Z
}

void getLocation(void)
{
    char gpsData[100];
    GPS_GetData(gpsData);
    // Parse GPS data to get latitude and longitude
    float lat = GPS_GetLatitude();
    float lon = GPS_GetLongitude();
    // Display location on LCD
    LCD_Print("Lat: %f", lat);
    LCD_Print("Lon: %f", lon);
    // Send location via SMS
    char location[100];
    sprintf(location, "https://www.google.com/maps/place/%f,%f", lat, lon);