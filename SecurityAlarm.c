#include <wiringPi.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PIR_PIN 1     // GPIO 18 → wiringPi pin 1
#define BUZZER_PIN 0  // GPIO 17 → wiringPi pin 0

// Function to capture photo
void capture_photo()
{
    char command[200];
    char timestamp[50];
    time_t now;
    struct tm *t;

    time(&now);
    t = localtime(&now);

    strftime(timestamp, sizeof(timestamp), "%Y%m%d-%H%M%S", t);

    // Create raspistill command
    sprintf(command,
            "raspistill -o /home/pi/security_photos/%s.jpg",
            timestamp);

    system(command);
    printf("Photo taken: %s.jpg\n", timestamp);
}

int main()
{
    // Initialize wiringPi
    if (wiringPiSetup() == -1)
    {
        printf("GPIO setup failed\n");
        return 1;
    }

    // Pin configuration
    pinMode(PIR_PIN, INPUT);
    pinMode(BUZZER_PIN, OUTPUT);

    // Create folder for photos
    system("mkdir -p /home/pi/security_photos");

    printf("Security Alarm System Activated\n");

    while (1)
    {
        if (digitalRead(PIR_PIN) == HIGH)
        {
            printf("Motion Detected!\n");

            digitalWrite(BUZZER_PIN, HIGH); // Buzzer ON
            capture_photo();                // Capture image
            delay(5000);                    // 5 seconds
            digitalWrite(BUZZER_PIN, LOW);  // Buzzer OFF

            delay(1000); // Prevent repeated detection
        }

        delay(1000);
    }

    return 0;
}