#include "ConstantMemory.cuh"

__constant__ alignas(GpuSettings) unsigned char cudaThreadSettingsStorage[sizeof(GpuSettings)];
__constant__ alignas(SimulationParameters) unsigned char cudaSimulationParametersStorage[sizeof(SimulationParameters)];
