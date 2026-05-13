#include <Arduino.h>
#include "Servo.h"
Servo myservo;
#define buzzer 3
#define sound A0
int threshold = 24;
enum State {
    NoSound,
    Sound
};
State currentState = NoSound;

void beep(int freq, int timeMs) {
    tone(buzzer, freq);
    delay(timeMs);
    noTone(buzzer);
}
void move1() {
    for(int i = 90; i <= 180; i++) {
        myservo.write(i);
        tone(buzzer, 600);
        delay(10);
    }
    noTone(buzzer);
}

void move2() {
    for(int i = 180; i >= 0; i--) {
        myservo.write(i);
        tone(buzzer, 300);
        delay(5);
    }
    noTone(buzzer);
}

void move3() {
    for(int i = 0; i < 5; i++) {

        myservo.write(60);
        beep(1000, 100);

        myservo.write(120);
        beep(1400, 100);
    }
}

void move4() {
    for(int i = 0; i <= 180; i += 20) {
        myservo.write(i);
        beep(500 + i * 5, 80);
    }
}

void move5() {

    myservo.write(0);
    beep(400, 200);

    myservo.write(180);
    beep(1200, 200);

    myservo.write(90);
}

void move6() {
    for(int i = 90; i <= 140; i++) {

        myservo.write(i);

        tone(buzzer, random(500, 1500));

        delay(15);
    }

    noTone(buzzer);
}

void move7() {

    for(int i = 0; i < 10; i++) {

        myservo.write(random(30, 150));

        beep(random(300, 2000), 50);
    }
}

void move8() {

    for(int i = 0; i <= 180; i += 5) {

        myservo.write(i);

        tone(buzzer, i * 10);

        delay(20);
    }

    noTone(buzzer);
}

void move9() {

    for(int i = 180; i >= 0; i -= 10) {

        myservo.write(i);

        beep(2000 - i * 8, 60);
    }
}

void move10() {

    for(int i = 0; i < 3; i++) {

        myservo.write(45);
        beep(800, 150);

        myservo.write(135);
        beep(1200, 150);

        myservo.write(90);
        beep(1600, 150);
    }
}
void (*moves[])() = {
    move1,
    move2,
    move3,
    move4,
    move5,
    move6,
    move7,
    move8,
    move9,
    move10
};
void greeting1() {

    // happy wave

    for(int i = 0; i < 3; i++) {

        myservo.write(60);
        beep(1200, 120);

        myservo.write(120);
        beep(1500, 120);
    }

    myservo.write(90);
}
void greeting2() {

    // slow greeting

    for(int i = 90; i <= 140; i++) {

        myservo.write(i);

        tone(buzzer, 700);

        delay(20);
    }

    noTone(buzzer);

    delay(300);

    for(int i = 140; i >= 40; i--) {

        myservo.write(i);

        tone(buzzer, 1000);

        delay(20);
    }

    noTone(buzzer);

    myservo.write(90);
}
void (*greetings[])() = {
    greeting1,
    greeting2
};
void setup() {
// write your initialization code here
    randomSeed(analogRead(A1));
    myservo.attach(10);
    pinMode(buzzer, OUTPUT);
    pinMode(sound, INPUT);
}

void loop() {
    int randomState = random(10);
    int surprisedState = random(2);
    int soundRead = analogRead(sound);
    if (soundRead > threshold) {
        currentState = Sound;
    }
    if (soundRead < threshold) {
        currentState = NoSound;
    }
    switch (currentState) {
        case NoSound:
            moves[randomState]();
            delay(random(4000, 15000));
            break;
        case Sound:
            greetings[surprisedState]();
            break;

    }
}