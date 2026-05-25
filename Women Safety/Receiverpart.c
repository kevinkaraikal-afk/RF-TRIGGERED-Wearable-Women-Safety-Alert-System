// Define pin modes and logic levels
#define INPUT 0
#define OUTPUT 1
#define HIGH 1
#define LOW 0

// Define pins (numeric values)
#define RF_RX_PIN  0
#define GPS_TX_PIN  1
#define GPS_RX_PIN  2
#define GSM_TX_PIN  3
#define GSM_RX_PIN  4
#define LCD_RS_PIN  5
#define LCD_EN_PIN  6
#define LCD_D4_PIN  7
#define LCD_D5_PIN  8
#define LCD_D6_PIN  9
#define LCD_D7_PIN  10

// Function prototypes
void pinMode(int pin, int mode);
void digitalWrite(int pin, int state);
int digitalRead(int pin);
void delay(int ms);
void gps_init(void);
void gsm_init(void);
void lcd_init(void);
void gps_get_location(void);
float gps_get_latitude(void);
float gps_get_longitude(void);
void gsm_send_sms(char *message);
void lcd_print(char *message);

// Define libraries



void setup() {
  // Initialize pins
  pinMode(RF_RX_PIN, INPUT);
  pinMode(GPS_TX_PIN, OUTPUT);
  pinMode(GPS_RX_PIN, INPUT);
  pinMode(GSM_TX_PIN, OUTPUT);
  pinMode(GSM_RX_PIN, INPUT);
  pinMode(LCD_RS_PIN, OUTPUT);
  pinMode(LCD_EN_PIN, OUTPUT);
  pinMode(LCD_D4_PIN, OUTPUT);
  pinMode(LCD_D5_PIN, OUTPUT);
  pinMode(LCD_D6_PIN, OUTPUT);
  pinMode(LCD_D7_PIN, OUTPUT);

  // Initialize libraries
  gps_init();
  gsm_init();
  lcd_init();
}

void loop() {
  if (digitalRead(RF_RX_PIN) == HIGH) {
    // Receive alert signal
    char sms[200];
    gps_get_location();
    sprintf(sms, "Emergency! Location: https://www.google.com/maps/place/%.6f,%.6f", gps_get_latitude(), gps_get_longitude());
    gsm_send_sms(sms);
    lcd_print("Emergency! Location sent.");
  }
}
