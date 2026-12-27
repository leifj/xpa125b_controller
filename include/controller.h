#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <Arduino.h>
#include <IPAddress.h>

bool loadConfig();
String getConfig();
bool saveConfig();
String getValue(String data, char separator, int index);
void handleTX(void);
String getRemoteIP();
const char* MAX3232serialRead(char term_char);
int get_elecraft_value(const char* message);
void callback(char* topic, byte* payload, unsigned int length);
void webServer(bool value);
void mqttConnect();
void handleNotFound();
bool setupBandData();
bool setupMAX3232();
bool setupAmplifier(String value);
bool setupHermes();
void getMode();
void getHybrid();
void getState();
void getBand();
void getFrequency();
void httpGetRigMode();
String getRigctlAddress();
String getRigctlPort();
String getRigctlServer();
void httpGetRigctlServer();
void setRigctlAddress(String address);
void setRigctlPort(String port);
bool testRigctlServer();
bool connectRigctl();
String sendRigctlCommand(const char* command);
void setRigctlFreq(String frequency);
void httpSetRigctlFreq(String value);
void setRigMode(String rigmode);
void httpSetRigMode(String value);
void setRigctlMode(String mode);
void httpSetRigctlMode(String value);
void setHybrid(String enable);
void setRigctlPtt(String ptt);
void httpSetRigctlPtt(String value);
void handleRoot();
void getStatus();
void getNetwork();
void getTxTime();
void getTxBlockTimer();
void setMode(String value);
void setBand(String band);
void setBandVoltage(int voltage);
bool regexMatch(const char* value, const char* regex);
void setFreq(String freq);
void setState(String state);
void setMQTT(String value);
void getMQTTConfig();
void setMQTTConfig(String serverName, String username, String password, String enabled);
void httpSetMQTTConfig(String serverName, String username, String password, String enabled);
void httpSetMode(String value);
void httpSetHybrid(String value);
void httpSetBand(String band);
void httpSetFreq(String freq);
void httpSetMQTT(String value);
void wifi(String state);
void serialPrintTime();
void serialPrint(String message);
void serialPrintln(String message);
void serialPrint(const char* message);
void serialPrintln(const char* message);
void serialPrint(int message);
void serialPrintln(int message);
void serialPrint(bool message);
void serialPrintln(bool message);
void serialPrint(byte message);
void serialPrintln(byte message);
void serialPrint(const IPAddress& message);
void serialPrintln(const IPAddress& message);
void processSerial(String serialValue);
void setup(void);
void loop(void);

#endif
