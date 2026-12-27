#include "drivers/display.h"
#include "config.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

namespace {
LiquidCrystal_I2C lcd27(0x27,LCD_COLS,LCD_ROWS);
LiquidCrystal_I2C lcd3f(0x3f,LCD_COLS,LCD_ROWS);
LiquidCrystal_I2C* lcd=nullptr;
String previousLines[LCD_ROWS], desiredLines[LCD_ROWS];
bool desiredBacklight=true;
uint32_t lastCheck=0, lastDraw=0;
bool firstDraw=true;
uint8_t address=0;
bool probe(uint8_t addr) {
    Wire.beginTransmission(addr);
    return Wire.endTransmission()==0;
}
void initLCD() {
    lastCheck=millis();
    address=probe(LCD_ADDRESS)?LCD_ADDRESS:probe(0x3f)?0x3f:0;
    if (!address) {
        lcd=nullptr;
        Serial.println("T2 LCD not detected at 0x27/0x3F; check power, I2C and contrast.");
        return;
    }
    lcd=address==0x3f?&lcd3f:&lcd27;
    lcd->init();
    Wire.setClock(100000);
    if(desiredBacklight) lcd->backlight(); else lcd->noBacklight();
    lcd->clear();
    firstDraw=true;
    for(uint8_t i=0;i<LCD_ROWS;++i) previousLines[i]="";
    Serial.printf("T2 LCD initialised at 0x%02X\n",address);
}
void refresh() {
    if(millis()-lastCheck>=2000) {
        lastCheck=millis();
        if(!lcd || !probe(address)) initLCD();
    }
    if(!lcd) return;
    if(!firstDraw && millis()-lastDraw<40) return;
    firstDraw=false; lastDraw=millis();
    for(uint8_t i=0;i<LCD_ROWS;++i) {
        if(desiredLines[i]==previousLines[i]) continue;
        lcd->setCursor(0,i);
        lcd->print(desiredLines[i]);
        previousLines[i]=desiredLines[i];
    }
}
String padded(const String& text) {
    String line=text.substring(0,LCD_COLS);
    while(line.length()<LCD_COLS) line+=' ';
    return line;
}
}
void beginDisplay() {
    Wire.begin(PIN_SDA,PIN_SCL);
    Wire.setClock(100000);
    desiredBacklight=true;
    for(uint8_t i=0;i<LCD_ROWS;++i) desiredLines[i]=padded("");
    initLCD();
}
void clearDisplay() {
    for(uint8_t i=0;i<LCD_ROWS;++i) desiredLines[i]=padded("");
    refresh();
}
void setBacklight(bool enabled) {
    desiredBacklight=enabled;
    if(lcd) {if(enabled) lcd->backlight(); else lcd->noBacklight();}
}
void displayLine(uint8_t row,const String& text) {
    if(row>=LCD_ROWS) return;
    desiredLines[row]=padded(text);
    refresh();
}
void displayScreen(const String& top,const String& bottom) {
    desiredLines[0]=padded(top); desiredLines[1]=padded(bottom);
    refresh();
}
