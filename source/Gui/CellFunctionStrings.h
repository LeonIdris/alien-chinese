#pragma once

#include <vector>
#include <string>
#include <map>

#include "EngineInterface/CellFunctionConstants.h"


using namespace std::string_literals;

namespace Const
{
    std::vector const CellFunctionStrings = {
        "神经元"s,
        "传输器"s,
        "构造器"s,
        "传感器"s,
        "神经"s,
        "攻击器"s,
        "注入器"s,
        "肌肉"s,
        "防御器"s,
        "重连器"s,
        "引爆器"s,
        "无"s};

    std::map<CellFunction, std::string> const CellFunctionToStringMap = {
        {CellFunction_Constructor, "构造器"},
        {CellFunction_Attacker, "攻击器"},
        {CellFunction_Injector, "注入器"},
        {CellFunction_Muscle, "肌肉"},
        {CellFunction_Nerve, "神经"},
        {CellFunction_Neuron, "神经元"},
        {CellFunction_Sensor, "传感器"},
        {CellFunction_Transmitter, "传输器"},
        {CellFunction_Defender, "防御器"},
        {CellFunction_Reconnector, "重连器"},
        {CellFunction_Detonator, "引爆器"},
        {CellFunction_None, "无"},
    };
}
