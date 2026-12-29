#ifndef INIT_H
#define INIT_H

#include <WiFi.h>

#include "../const/index.h"

void initWiFi();
void updateEthernetInfo(Info* info);
void loopWiFi(uint32_t now);
extern Settings settings;
extern Info infoFS;
extern uint8_t isConnected;

#endif