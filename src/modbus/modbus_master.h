#ifndef MODBUS_MASTER_H
#define MODBUS_MASTER_H

#include <stddef.h>
#include <stdint.h>

void setupMaster();
void resetMaster();
void loopMaster(uint32_t now);
bool masterQueueWrite(uint8_t pointIndex, double value, const char* text);
bool masterBusy();
void masterAbort();
void registerMasterFunctions();

#endif
