#pragma once

#include "EngineInterface/SimulationParameters.h"
#include "EngineInterface/GpuSettings.h"

__constant__ extern unsigned char cudaThreadSettingsStorage[sizeof(GpuSettings)];
__constant__ extern unsigned char cudaSimulationParametersStorage[sizeof(SimulationParameters)];

#define cudaThreadSettings        (*reinterpret_cast<GpuSettings*>(cudaThreadSettingsStorage))
#define cudaSimulationParameters  (*reinterpret_cast<SimulationParameters*>(cudaSimulationParametersStorage))
