#include <WiFi.h>
#include <ESP_Mail_Client.h>

// ----------------------------
// WiFi Credentials
// ----------------------------
const char* ssid     = "realme 11 Pro+ 5G";
const char* password = "p39eazbk";

// ----------------------------
// Gmail SMTP Settings
// ----------------------------
#define SMTP_HOST "smtp.gmail.com"
#define SMTP_PORT 465

// Sender Gmail
#define AUTHOR_EMAIL    "tathagatabn.official@gmail.com"
// Insert YOUR 16-digit app password below:
#define AUTHOR_PASSWORD "njlx ndfe mxme lpow"

// Receiver Email
#define RECIPIENT_EMAIL "ee25mr002@iitdh.ac.in"

// ----------------------------
// Create SMTP session object
// ----------------------------
SMTPSession smtp;

// SMS buffer
String sms_buffer = "";

// ----------------------------
// Callback for debug info
// ----------------------------
void smtpCallback(SMTP_Status status){
  Serial.println(status.info());
}

void sendEmail(String message)
{
  Serial.println("\nPreparing email...");

  smtp.debug(1);
  smtp.callback(smtpCallback);

  ESP_Mail_Session session;

  session.server.host_name = SMTP_HOST;
  session.server.port = SMTP_PORT;
  session.login.email = AUTHOR_EMAIL;
  session.login.password = AUTHOR_PASSWORD;
  session.login.user_domain = "";

  SMTP_Message msg;

  msg.sender.name = "SMS Gateway";
  msg.sender.email = AUTHOR_EMAIL;

  msg.subject = "New SMS Received";
  msg.addRecipient("User", RECIPIENT_EMAIL);

  msg.text.content = message.c_str();
  msg.text.charSet = "utf-8";
  msg.text.transfer_encoding = Content_Transfer_Encoding::enc_7bit;

  if (!smtp.connect(&session))
  {
    Serial.println("Failed to connect to Gmail SMTP server");
    return;
  }

  if (!MailClient.sendMail(&smtp, &msg))
    Serial.println("Email send failed!");
  else
    Serial.println("Email sent successfully!");
}

void setup() {
  Serial.begin(115200);

  // UART from TM4C
  Serial2.begin(9600, SERIAL_8N1, 16, 17);

  Serial.println("Connecting to WiFi...");
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected.");
}

void loop() {

  // Read SMS data arriving from TM4C
  while (Serial2.available()) {
    char c = Serial2.read();
    Serial.print(c);

    sms_buffer += c;

    // SMS ends with newline
    if (c == '\n') {
      String cleaned = sms_buffer;
      cleaned.trim();

      if (cleaned.length() > 0) {
        Serial.println("\nSending SMS to Email:");
        Serial.println(cleaned);

        sendEmail(cleaned);
      }

      sms_buffer = "";
    }
  }
}
