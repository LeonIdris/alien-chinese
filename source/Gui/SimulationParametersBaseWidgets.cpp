#include "SimulationParametersBaseWidgets.h"

#include <imgui.h>

#include "EngineInterface/Descriptions.h"
#include "EngineInterface/SimulationFacade.h"
#include "EngineInterface/SimulationParametersEditService.h"
#include "EngineInterface/SimulationParametersTypes.h"
#include "EngineInterface/SimulationParametersUpdateConfig.h"
#include "EngineInterface/SimulationParametersValidationService.h"

#include "AlienImGui.h"
#include "CellFunctionStrings.h"
#include "HelpStrings.h"
#include "SimulationParametersMainWindow.h"

namespace
{
    auto constexpr RightColumnWidth = 285.0f;

    template <int numRows, int numCols, typename T>
    std::vector<std::vector<T>> toVector(T const v[numRows][numCols])
    {
        std::vector<std::vector<T>> result;
        for (int row = 0; row < numRows; ++row) {
            std::vector<T> rowVector;
            for (int col = 0; col < numCols; ++col) {
                rowVector.emplace_back(v[row][col]);
            }
            result.emplace_back(rowVector);
        }
        return result;
    }
}

void _SimulationParametersBaseWidgets::init(SimulationFacade const& simulationFacade)
{
    _simulationFacade = simulationFacade;
    for (int i = 0; i < CellFunction_Count; ++i) {
        _cellFunctionStrings.emplace_back(Const::CellFunctionToStringMap.at(i));
    }
}

void _SimulationParametersBaseWidgets::process()
{
    auto parameters = _simulationFacade->getSimulationParameters();
    auto origParameters = _simulationFacade->getOriginalSimulationParameters();
    auto lastParameters = parameters;

    /**
     * General
     */
    if (AlienImGui::BeginTreeNode(AlienImGui::TreeNodeParameters().name("常规"))) {
        AlienImGui::InputText(
            AlienImGui::InputTextParameters().name("项目名称").textWidth(RightColumnWidth).defaultValue(origParameters.projectName),
            parameters.projectName,
            sizeof(Char64) / sizeof(char));
    }
    AlienImGui::EndTreeNode();
    /**
     * Rendering
     */
    if (AlienImGui::BeginTreeNode(AlienImGui::TreeNodeParameters().name("可视化"))) {
        AlienImGui::ColorButtonWithPicker(
            AlienImGui::ColorButtonWithPickerParameters().name("背景颜色").textWidth(RightColumnWidth).defaultValue(origParameters.backgroundColor),
            parameters.backgroundColor,
            _backupColor,
            _zoneColorPalette.getReference());
        AlienImGui::Switcher(
            AlienImGui::SwitcherParameters()
                .name("主要细胞着色")
                .textWidth(RightColumnWidth)
                .defaultValue(origParameters.cellColoring)
                .values(
                    {"能量",
                     "标准细胞颜色",
                     "突变体",
                     "突变体与细胞功能",
                     "细胞状态",
                     "基因组复杂度",
                     "单一细胞功能",
                     "所有细胞功能"})
                .tooltip(Const::ColoringParameterTooltip),
            parameters.cellColoring);
        if (parameters.cellColoring == CellColoring_CellFunction) {
            AlienImGui::Switcher(
                AlienImGui::SwitcherParameters()
                    .name("高亮细胞功能")
                    .textWidth(RightColumnWidth)
                    .defaultValue(origParameters.highlightedCellFunction)
                    .values(_cellFunctionStrings)
                    .tooltip("可在此选择要高亮显示的特定细胞功能类型。"),
                parameters.highlightedCellFunction);
        }
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("细胞半径")
                .textWidth(RightColumnWidth)
                .min(0)
                .max(0.5f)
                .defaultValue(&origParameters.cellRadius)
                .tooltip("以单位长度指定所绘制细胞的半径。"),
            &parameters.cellRadius);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("细胞活动的缩放级别")
                .textWidth(RightColumnWidth)
                .min(0)
                .max(32.0f)
                .infinity(true)
                .defaultValue(&origParameters.zoomLevelNeuronalActivity)
                .tooltip("神经活动变为可见时的缩放级别。"),
            &parameters.zoomLevelNeuronalActivity);
        AlienImGui::Checkbox(
            AlienImGui::CheckboxParameters()
                .name("攻击可视化")
                .textWidth(RightColumnWidth)
                .defaultValue(origParameters.attackVisualization)
                .tooltip("如果激活，攻击器细胞的成功攻击将被可视化显示。"),
            parameters.attackVisualization);
        AlienImGui::Checkbox(
            AlienImGui::CheckboxParameters()
                .name("肌肉运动可视化")
                .textWidth(RightColumnWidth)
                .defaultValue(origParameters.muscleMovementVisualization)
                .tooltip("如果激活，肌肉细胞的运动方向将被可视化显示。"),
            parameters.muscleMovementVisualization);
        AlienImGui::Checkbox(
            AlienImGui::CheckboxParameters()
                .name("无边界渲染")
                .textWidth(RightColumnWidth)
                .defaultValue(origParameters.borderlessRendering)
                .tooltip("如果激活，模拟将在视口中周期性地渲染。"),
            parameters.borderlessRendering);
        AlienImGui::Checkbox(
            AlienImGui::CheckboxParameters()
                .name("自适应空间网格")
                .textWidth(RightColumnWidth)
                .defaultValue(origParameters.gridLines)
                .tooltip("根据缩放级别在背景中绘制合适的网格。"),
            parameters.gridLines);
        AlienImGui::Checkbox(
            AlienImGui::CheckboxParameters()
                .name("标记参考域")
                .textWidth(RightColumnWidth)
                .defaultValue(origParameters.markReferenceDomain)
                .tooltip("在世界重复出现之前沿其边界绘制边线。"),
            parameters.markReferenceDomain);
        AlienImGui::Checkbox(
            AlienImGui::CheckboxParameters()
                .name("显示辐射源")
                .textWidth(RightColumnWidth)
                .defaultValue(origParameters.showRadiationSources)
                .tooltip("在辐射源中心绘制红色十字。"),
            parameters.showRadiationSources);
    }
    AlienImGui::EndTreeNode();

    /**
     * Numerics
     */
    if (AlienImGui::BeginTreeNode(AlienImGui::TreeNodeParameters().name("数值计算"))) {
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("时间步长")
                .textWidth(RightColumnWidth)
                .min(0)
                .max(1.0f)
                .defaultValue(&origParameters.timestepSize)
                .tooltip(std::string("单个模拟步骤中计算的时间长度。较小的值会提高模拟的精度，"
                                     "而较大的值可能导致数值不稳定。")),
            &parameters.timestepSize);
    }
    AlienImGui::EndTreeNode();

    /**
     * Physics: Motion
     */
    if (AlienImGui::BeginTreeNode(AlienImGui::TreeNodeParameters().name("物理：运动"))) {
        if (AlienImGui::Switcher(
                AlienImGui::SwitcherParameters()
                    .name("运动类型")
                    .textWidth(RightColumnWidth)
                    .defaultValue(origParameters.motionType)
                    .values({"流体动力学", "基于碰撞"})
                    .tooltip(std::string(
                        "在此定义粒子运动的算法。如果选择“流体动力学”，将使用 SPH 流体求解器来"
                        "计算作用力。此时粒子的行为类似于（可压缩的）液体或气体。另一个选项“基于碰撞”"
                        "则根据粒子碰撞来计算作用力，更适合用于固体的力学模拟。")),
                parameters.motionType)) {
            if (parameters.motionType == MotionType_Fluid) {
                parameters.motionData.fluidMotion = FluidMotion();
            } else {
                parameters.motionData.collisionMotion = CollisionMotion();
            }
        }
        if (parameters.motionType == MotionType_Fluid) {
            AlienImGui::SliderFloat(
                AlienImGui::SliderFloatParameters()
                    .name("平滑长度")
                    .textWidth(RightColumnWidth)
                    .min(0)
                    .max(3.0f)
                    .defaultValue(&origParameters.motionData.fluidMotion.smoothingLength)
                    .tooltip(std::string("平滑长度决定了计算密度、压力和粘度时相邻粒子的影响范围。"
                                         "过小的值会导致数值不稳定，而过大的值"
                                         "会导致粒子彼此漂离。")),
                &parameters.motionData.fluidMotion.smoothingLength);
            AlienImGui::SliderFloat(
                AlienImGui::SliderFloatParameters()
                    .name("压力")
                    .textWidth(RightColumnWidth)
                    .min(0)
                    .max(0.3f)
                    .defaultValue(&origParameters.motionData.fluidMotion.pressureStrength)
                    .tooltip(std::string("此参数用于控制压力的强度。")),
                &parameters.motionData.fluidMotion.pressureStrength);
            AlienImGui::SliderFloat(
                AlienImGui::SliderFloatParameters()
                    .name("粘度")
                    .textWidth(RightColumnWidth)
                    .min(0)
                    .max(0.3f)
                    .defaultValue(&origParameters.motionData.fluidMotion.viscosityStrength)
                    .tooltip(std::string("此参数用于控制粘度的强度。较大的值会带来更平滑的运动。")),
                &parameters.motionData.fluidMotion.viscosityStrength);
        } else {
            AlienImGui::SliderFloat(
                AlienImGui::SliderFloatParameters()
                    .name("排斥强度")
                    .textWidth(RightColumnWidth)
                    .min(0)
                    .max(0.3f)
                    .defaultValue(&origParameters.motionData.collisionMotion.cellRepulsionStrength)
                    .tooltip(std::string("两个未连接细胞之间排斥力的强度。")),
                &parameters.motionData.collisionMotion.cellRepulsionStrength);
            AlienImGui::SliderFloat(
                AlienImGui::SliderFloatParameters()
                    .name("最大碰撞距离")
                    .textWidth(RightColumnWidth)
                    .min(0)
                    .max(3.0f)
                    .defaultValue(&origParameters.motionData.collisionMotion.cellMaxCollisionDistance)
                    .tooltip(std::string("两个细胞之间可能发生碰撞的最大距离。")),
                &parameters.motionData.collisionMotion.cellMaxCollisionDistance);
        }
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("摩擦力")
                .textWidth(RightColumnWidth)
                .min(0)
                .max(1.0f)
                .logarithmic(true)
                .format("%.4f")
                .defaultValue(&origParameters.baseValues.friction)
                .tooltip(std::string("指定每个时间步中速度被减缓的比例。")),
            &parameters.baseValues.friction);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("刚性")
                .textWidth(RightColumnWidth)
                .min(0)
                .max(1.0f)
                .format("%.2f")
                .defaultValue(&origParameters.baseValues.rigidity)
                .tooltip(std::string(
                    "控制相连细胞的刚性。\n较高的值会使相连细胞更像一个刚体那样统一地运动。")),
            &parameters.baseValues.rigidity);
    }
    AlienImGui::EndTreeNode();

    /**
     * Physics: Thresholds
     */
    if (AlienImGui::BeginTreeNode(AlienImGui::TreeNodeParameters().name("物理：阈值"))) {
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("最大速度")
                .textWidth(RightColumnWidth)
                .min(0)
                .max(6.0f)
                .defaultValue(&origParameters.cellMaxVelocity)
                .tooltip(std::string("细胞可达到的最大速度。")),
            &parameters.cellMaxVelocity);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("最大作用力")
                .textWidth(RightColumnWidth)
                .min(0)
                .max(3.0f)
                .colorDependence(true)
                .defaultValue(origParameters.baseValues.cellMaxForce)
                .tooltip(std::string("在不导致细胞解体的情况下可施加于细胞的最大作用力。")),
            parameters.baseValues.cellMaxForce);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("最小距离")
                .textWidth(RightColumnWidth)
                .min(0)
                .max(1.0f)
                .defaultValue(&origParameters.cellMinDistance)
                .tooltip(std::string("两个细胞之间的最小距离。")),
            &parameters.cellMinDistance);
    }
    AlienImGui::EndTreeNode();

    /**
     * Physics: Binding
     */
    if (AlienImGui::BeginTreeNode(AlienImGui::TreeNodeParameters().name("物理：连接"))) {
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("最大距离")
                .textWidth(RightColumnWidth)
                .min(0)
                .max(5.0f)
                .colorDependence(true)
                .defaultValue(origParameters.cellMaxBindingDistance)
                .tooltip(std::string("两个细胞之间能够建立连接的最大距离。")),
            parameters.cellMaxBindingDistance);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("融合速度")
                .textWidth(RightColumnWidth)
                .min(0)
                .max(2.0f)
                .defaultValue(&origParameters.baseValues.cellFusionVelocity)
                .tooltip(std::string("两个碰撞细胞之间能够建立连接所需的最小相对速度。")),
            &parameters.baseValues.cellFusionVelocity);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("最大能量")
                .textWidth(RightColumnWidth)
                .min(50.0f)
                .max(10000000.0f)
                .logarithmic(true)
                .infinity(true)
                .format("%.0f")
                .defaultValue(&origParameters.baseValues.cellMaxBindingEnergy)
                .tooltip(std::string("细胞能够与相邻细胞保持连接的最大能量。如果细胞的能量超过此"
                                     "值，所有连接将被摧毁。")),
            &parameters.baseValues.cellMaxBindingEnergy);
    }
    AlienImGui::EndTreeNode();

    /**
     * Physics: Radiation
     */
    if (AlienImGui::BeginTreeNode(AlienImGui::TreeNodeParameters().name("物理：辐射"))) {
        auto& editService = SimulationParametersEditService::get();
        auto strength = editService.getRadiationStrengths(parameters);
        auto origStrengths = editService.getRadiationStrengths(origParameters);
        auto editedStrength = strength;
        if (AlienImGui::SliderFloat(
                AlienImGui::SliderFloatParameters()
                    .name("相对强度")
                    .textWidth(RightColumnWidth)
                    .min(0.0f)
                    .max(1.0f)
                    .format("%.3f")
                    .defaultValue(&origStrengths.values.front())
                    .tooltip("细胞会随时间发射能量粒子。其中一部分能量可以直接在细胞附近释放，其余则"
                             "由某个可用的辐射源加以利用。此参数决定了分配给细胞附近所发射能量粒子的能量比例。"
                             "允许的取值范围在 0 到 1 之间。"),
                &editedStrength.values.front(),
                nullptr,
                &parameters.baseStrengthRatioPinned)) {
            editService.adaptRadiationStrengths(editedStrength, strength, 0);
            editService.applyRadiationStrengths(parameters, editedStrength);
        }

        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("吸收系数")
                .textWidth(RightColumnWidth)
                .logarithmic(true)
                .colorDependence(true)
                .min(0)
                .max(1.0)
                .format("%.4f")
                .defaultValue(origParameters.baseValues.radiationAbsorption)
                .tooltip("可在此指定细胞能够从入射能量粒子中吸收的能量比例。"),
            parameters.baseValues.radiationAbsorption);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("辐射类型 I：强度")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(0)
                .max(0.01f)
                .logarithmic(true)
                .format("%.6f")
                .defaultValue(origParameters.baseValues.radiationCellAgeStrength)
                .tooltip("表示老化细胞所发射粒子的能量高低。"),
            parameters.baseValues.radiationCellAgeStrength);
        AlienImGui::SliderInt(
            AlienImGui::SliderIntParameters()
                .name("辐射类型 I：最小年龄")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .infinity(true)
                .min(0)
                .max(10000000)
                .logarithmic(true)
                .defaultValue(origParameters.radiationMinCellAge)
                .tooltip("可在此定义细胞开始发射能量粒子的最小年龄。"),
            parameters.radiationMinCellAge);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("辐射类型 II：强度")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(0)
                .max(0.01f)
                .logarithmic(true)
                .format("%.6f")
                .defaultValue(origParameters.highRadiationFactor)
                .tooltip("表示高能量细胞所发射粒子的能量高低。"),
            parameters.highRadiationFactor);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("辐射类型 II：能量阈值")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .infinity(true)
                .min(0)
                .max(100000.0f)
                .logarithmic(true)
                .format("%.1f")
                .defaultValue(origParameters.highRadiationMinCellEnergy)
                .tooltip("可在此定义细胞开始发射能量粒子的最小能量。"),
            parameters.highRadiationMinCellEnergy);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("最小分裂能量")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .infinity(true)
                .min(1.0f)
                .max(10000.0f)
                .logarithmic(true)
                .format("%.0f")
                .defaultValue(origParameters.particleSplitEnergy)
                .tooltip("能量粒子分裂为两个粒子所需达到的最小能量，分裂时它会获得一个小的动量。"
                         "分裂不会立即发生，而是在经过一定时间后才发生。"),
            parameters.particleSplitEnergy);
        AlienImGui::Checkbox(
            AlienImGui::CheckboxParameters()
                .name("能量转化为细胞")
                .textWidth(RightColumnWidth)
                .defaultValue(origParameters.particleTransformationAllowed)
                .tooltip("如果激活，当能量粒子的能量超过正常能量值时，它将转化为一个细胞。"),
            parameters.particleTransformationAllowed);
    }
    AlienImGui::EndTreeNode();

    /**
     * Cell life cycle
     */
    ImGui::PushID("Transformation");
    if (AlienImGui::BeginTreeNode(AlienImGui::TreeNodeParameters().name("细胞生命周期"))) {
        AlienImGui::SliderInt(
            AlienImGui::SliderIntParameters()
                .name("最大年龄")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .logarithmic(true)
                .infinity(true)
                .min(1)
                .max(10000000)
                .defaultValue(origParameters.cellMaxAge)
                .tooltip("定义细胞的最大年龄。如果细胞超过此年龄，它将转化为一个能量粒子。"),
            parameters.cellMaxAge);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("最小能量")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(10.0f)
                .max(200.0f)
                .defaultValue(origParameters.baseValues.cellMinEnergy)
                .tooltip("细胞存在所需的最小能量。"),
            parameters.baseValues.cellMinEnergy);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("正常能量")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(10.0f)
                .max(200.0f)
                .defaultValue(origParameters.cellNormalEnergy)
                .tooltip("在此定义细胞的正常能量值。它在多种情形下用作参考值："
                         "\n\n" ICON_FA_CHEVRON_RIGHT
                         " 攻击器和传输器细胞：当这些细胞的能量高于正常值时，部分能量会被分配给"
                         "周围的细胞。\n\n" ICON_FA_CHEVRON_RIGHT
                         " 构造器细胞：创建新细胞需要消耗能量。仅当构造器细胞的"
                         "剩余能量不低于正常值时，才会执行新细胞的创建。\n\n" ICON_FA_CHEVRON_RIGHT
                         " 如果激活了能量粒子转化为"
                         "细胞的功能，当能量粒子的能量超过正常值时，它将转化为一个细胞。"),
            parameters.cellNormalEnergy);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("濒死细胞的衰变率")
                .colorDependence(true)
                .textWidth(RightColumnWidth)
                .min(1e-6f)
                .max(0.1f)
                .format("%.6f")
                .logarithmic(true)
                .defaultValue(origParameters.baseValues.cellDeathProbability)
                .tooltip("当细胞处于“濒死”状态时，每个时间步中其解体（即转化为能量粒子）的概率。"
                         "当满足以下任一条件时可能发生此情况：\n\n" ICON_FA_CHEVRON_RIGHT
                         " 细胞能量过低。\n\n" ICON_FA_CHEVRON_RIGHT " 细胞已超过其最大年龄。"),
            parameters.baseValues.cellDeathProbability);
        AlienImGui::Switcher(
            AlienImGui::SwitcherParameters()
                .name("细胞死亡后果")
                .textWidth(RightColumnWidth)
                .defaultValue(origParameters.cellDeathConsequences)
                .values({"无", "整个有机体死亡", "脱离的有机体部分死亡"})
                .tooltip("可在此定义当有机体中某个细胞处于“濒死”状态时会发生什么。\n\n" ICON_FA_CHEVRON_RIGHT
                         " 无：仅该细胞死亡。\n\n" ICON_FA_CHEVRON_RIGHT
                         " 整个有机体死亡：该有机体的所有细胞也将死亡。\n\n" ICON_FA_CHEVRON_RIGHT
                         " 脱离的有机体部分死亡：仅有机体中不再与"
                         "自复制构造器细胞相连的部分死亡。"),
            parameters.cellDeathConsequences);
    }
    AlienImGui::EndTreeNode();
    ImGui::PopID();

    /**
     * Mutations
     */
    if (AlienImGui::BeginTreeNode(AlienImGui::TreeNodeParameters().name("基因组复制突变"))) {
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("神经网络")
                .textWidth(RightColumnWidth)
                .min(0.0f)
                .max(1.0f)
                .format("%.7f")
                .logarithmic(true)
                .colorDependence(true)
                .defaultValue(origParameters.baseValues.cellCopyMutationNeuronData)
                .tooltip("此类突变可以改变基因组中编码的每个神经元细胞神经网络的权重、偏置和激活"
                         "函数。"),
            parameters.baseValues.cellCopyMutationNeuronData);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("细胞属性")
                .textWidth(RightColumnWidth)
                .min(0.0f)
                .max(1.0f)
                .format("%.7f")
                .logarithmic(true)
                .colorDependence(true)
                .defaultValue(origParameters.baseValues.cellCopyMutationCellProperties)
                .tooltip("此类突变会改变一个随机属性（例如（输入）执行顺序编号、所需能量、输出阻断以及"
                         "功能特定的属性，如传感器的最小密度、神经网络权重等）。空间结构、颜色、细胞"
                         "功能类型和自复制能力不会改变。此突变应用于基因组中编码的每个细胞。"),
            parameters.baseValues.cellCopyMutationCellProperties);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("几何结构")
                .textWidth(RightColumnWidth)
                .min(0.0f)
                .max(1.0f)
                .format("%.7f")
                .logarithmic(true)
                .colorDependence(true)
                .defaultValue(origParameters.baseValues.cellCopyMutationGeometry)
                .tooltip("此类突变会改变几何类型、连接距离、刚度和单一构造标志。"
                         "改变的概率由指定值乘以基因组中编码细胞的数量给出。"),
            parameters.baseValues.cellCopyMutationGeometry);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("自定义几何结构")
                .textWidth(RightColumnWidth)
                .min(0.0f)
                .max(1.0f)
                .format("%.7f")
                .logarithmic(true)
                .colorDependence(true)
                .defaultValue(origParameters.baseValues.cellCopyMutationCustomGeometry)
                .tooltip("此类突变仅改变自定义几何结构的角度和所需连接。改变的概率由"
                         "指定值乘以基因组中编码细胞的数量给出。"),
            parameters.baseValues.cellCopyMutationCustomGeometry);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("细胞功能类型")
                .textWidth(RightColumnWidth)
                .min(0.0f)
                .max(1.0f)
                .format("%.7f")
                .logarithmic(true)
                .colorDependence(true)
                .defaultValue(origParameters.baseValues.cellCopyMutationCellFunction)
                .tooltip("此类突变会改变细胞功能的类型。改变后的细胞功能将具有随机属性。改变的"
                         "概率由指定值乘以基因组中编码细胞的数量给出。如果禁用了“保留"
                         "自复制”标志，它还可以通过将构造器改变为"
                         "其他类型或反之来改变自复制能力。"),
            parameters.baseValues.cellCopyMutationCellFunction);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("插入")
                .textWidth(RightColumnWidth)
                .min(0.0f)
                .max(1.0f)
                .format("%.7f")
                .logarithmic(true)
                .colorDependence(true)
                .defaultValue(origParameters.baseValues.cellCopyMutationInsertion)
                .tooltip("此类突变在基因组的随机位置插入一个新的细胞描述。改变的概率由"
                         "指定值乘以基因组中编码细胞的数量给出。"),
            parameters.baseValues.cellCopyMutationInsertion);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("删除")
                .textWidth(RightColumnWidth)
                .min(0.0f)
                .max(1.0f)
                .format("%.7f")
                .logarithmic(true)
                .colorDependence(true)
                .defaultValue(origParameters.baseValues.cellCopyMutationDeletion)
                .tooltip("此类突变在基因组的随机位置删除一个细胞描述。改变的概率由"
                         "指定值乘以基因组中编码细胞的数量给出。"),
            parameters.baseValues.cellCopyMutationDeletion);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("平移")
                .textWidth(RightColumnWidth)
                .min(0.0f)
                .max(1.0f)
                .format("%.7f")
                .logarithmic(true)
                .colorDependence(true)
                .defaultValue(origParameters.baseValues.cellCopyMutationTranslation)
                .tooltip("此类突变将基因组中随机位置的一段细胞描述块移动到一个新的随机位置。"),
            parameters.baseValues.cellCopyMutationTranslation);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("复制")
                .textWidth(RightColumnWidth)
                .min(0.0f)
                .max(1.0f)
                .format("%.7f")
                .logarithmic(true)
                .colorDependence(true)
                .defaultValue(origParameters.baseValues.cellCopyMutationDuplication)
                .tooltip("此类突变将基因组中随机位置的一段细胞描述块复制到一个新的随机位置。"),
            parameters.baseValues.cellCopyMutationDuplication);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("单个细胞颜色")
                .textWidth(RightColumnWidth)
                .min(0.0f)
                .max(1.0f)
                .format("%.7f")
                .logarithmic(true)
                .colorDependence(true)
                .defaultValue(origParameters.baseValues.cellCopyMutationCellColor)
                .tooltip("此类突变通过使用指定的颜色转换来改变基因组中单个细胞描述的颜色。"
                         "改变的概率由指定值乘以基因组中编码细胞的数量给出。"),
            parameters.baseValues.cellCopyMutationCellColor);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("子基因组颜色")
                .textWidth(RightColumnWidth)
                .min(0.0f)
                .max(1.0f)
                .format("%.7f")
                .logarithmic(true)
                .colorDependence(true)
                .defaultValue(origParameters.baseValues.cellCopyMutationSubgenomeColor)
                .tooltip("此类突变通过使用指定的颜色转换来改变子基因组中所有细胞描述的颜色。"),
            parameters.baseValues.cellCopyMutationSubgenomeColor);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("基因组颜色")
                .textWidth(RightColumnWidth)
                .min(0.0f)
                .max(1.0f)
                .format("%.7f")
                .logarithmic(true)
                .colorDependence(true)
                .defaultValue(origParameters.baseValues.cellCopyMutationGenomeColor)
                .tooltip("此类突变通过使用指定的颜色转换来改变基因组中所有细胞描述的颜色。"),
            parameters.baseValues.cellCopyMutationGenomeColor);
        AlienImGui::CheckboxColorMatrix(
            AlienImGui::CheckboxColorMatrixParameters()
                .name("颜色转换")
                .textWidth(RightColumnWidth)
                .defaultValue(toVector<MAX_COLORS, MAX_COLORS>(origParameters.cellCopyMutationColorTransitions))
                .tooltip("颜色转换用于颜色突变。行索引表示源颜色，列索引表示目标"
                         "颜色。"),
            parameters.cellCopyMutationColorTransitions);
        AlienImGui::Checkbox(
            AlienImGui::CheckboxParameters()
                .name("防止基因组深度增加")
                .textWidth(RightColumnWidth)
                .defaultValue(origParameters.cellCopyMutationPreventDepthIncrease)
                .tooltip(std::string("由于基因组可以包含子基因组，因此它具有树状结构。如果激活此标志，突变将"
                                     "不会增加基因组结构的深度。")),
            parameters.cellCopyMutationPreventDepthIncrease);
        auto preserveSelfReplication = !parameters.cellCopyMutationSelfReplication;
        AlienImGui::Checkbox(
            AlienImGui::CheckboxParameters()
                .name("保留自复制")
                .textWidth(RightColumnWidth)
                .defaultValue(!origParameters.cellCopyMutationSelfReplication)
                .tooltip("如果禁用，突变还可以通过将构造器细胞改变为"
                         "其他类型或反之来改变基因组中的自复制能力。"),
            preserveSelfReplication);
        parameters.cellCopyMutationSelfReplication = !preserveSelfReplication;
    }
    AlienImGui::EndTreeNode();

    /**
     * Attacker
     */
    ImGui::PushID("Attacker");
    if (AlienImGui::BeginTreeNode(AlienImGui::TreeNodeParameters().name("细胞功能：攻击器"))) {
        AlienImGui::InputFloatColorMatrix(
            AlienImGui::InputFloatColorMatrixParameters()
                .name("食物链颜色矩阵")
                .max(1)
                .textWidth(RightColumnWidth)
                .tooltip("此矩阵可用于决定一个细胞攻击另一个细胞的有效程度。攻击细胞的颜色对应"
                         "行"
                         "号，被攻击细胞的颜色对应列号。值为 0 表示被攻击的细胞无法被消化，"
                         "即无法获得能量。值为 1 表示在消化过程中可获得最大能量。\n\n示例："
                         "如果"
                         "在第 2 行（红色）和第 3 列（绿色）输入 0，则表示红色细胞无法吃掉绿色细胞。")
                .defaultValue(toVector<MAX_COLORS, MAX_COLORS>(origParameters.baseValues.cellFunctionAttackerFoodChainColorMatrix)),
            parameters.baseValues.cellFunctionAttackerFoodChainColorMatrix);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("攻击强度")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .logarithmic(true)
                .min(0)
                .max(0.5f)
                .defaultValue(origParameters.cellFunctionAttackerStrength)
                .tooltip("表示被成功攻击的细胞所削弱的能量比例。不过，这一能量比例可能"
                         "受到攻击器模拟参数中其他可调因素的影响。"),
            parameters.cellFunctionAttackerStrength);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("攻击半径")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(0)
                .max(3.0f)
                .defaultValue(origParameters.cellFunctionAttackerRadius)
                .tooltip("攻击器细胞能够攻击另一个细胞的最大距离。"),
            parameters.cellFunctionAttackerRadius);
        AlienImGui::InputFloatColorMatrix(
            AlienImGui::InputFloatColorMatrixParameters()
                .name("复杂有机体保护")
                .textWidth(RightColumnWidth)
                .min(0)
                .max(20.0f)
                .defaultValue(toVector<MAX_COLORS, MAX_COLORS>(origParameters.baseValues.cellFunctionAttackerGenomeComplexityBonus))
                .tooltip("此参数越大，攻击基因组更复杂的有机体时能获得的能量就越少。"),
            parameters.baseValues.cellFunctionAttackerGenomeComplexityBonus);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("能量消耗")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(0)
                .max(1.0f)
                .format("%.5f")
                .logarithmic(true)
                .defaultValue(origParameters.baseValues.cellFunctionAttackerEnergyCost)
                .tooltip("细胞每次尝试攻击时以发射能量粒子的形式损失的能量。"),
            parameters.baseValues.cellFunctionAttackerEnergyCost);
        AlienImGui::Checkbox(
            AlienImGui::CheckboxParameters()
                .name("摧毁细胞")
                .textWidth(RightColumnWidth)
                .defaultValue(origParameters.cellFunctionAttackerDestroyCells)
                .tooltip("如果激活，攻击器细胞能够摧毁其他细胞。如果禁用，它仅会对其造成伤害。"),
            parameters.cellFunctionAttackerDestroyCells);
    }
    AlienImGui::EndTreeNode();
    ImGui::PopID();

    /**
     * Constructor
     */
    if (AlienImGui::BeginTreeNode(AlienImGui::TreeNodeParameters().name("细胞功能：构造器"))) {
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("连接距离")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(0.1f)
                .max(3.0f)
                .defaultValue(origParameters.cellFunctionConstructorConnectingCellMaxDistance)
                .tooltip("构造器可以在此距离内自动将所构造的细胞连接到附近的其他细胞。"),
            parameters.cellFunctionConstructorConnectingCellMaxDistance);
        AlienImGui::Checkbox(
            AlienImGui::CheckboxParameters()
                .name("完整性检查")
                .textWidth(RightColumnWidth)
                .defaultValue(origParameters.cellFunctionConstructorCheckCompletenessForSelfReplication)
                .tooltip("如果激活，只有当细胞网络中所有其他非自复制构造器都已"
                         "完成时，自复制过程才能开始。"),
            parameters.cellFunctionConstructorCheckCompletenessForSelfReplication);
    }
    AlienImGui::EndTreeNode();

    /**
     * Defender
     */
    if (AlienImGui::BeginTreeNode(AlienImGui::TreeNodeParameters().name("细胞功能：防御器"))) {
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("反攻击器强度")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(1.0f)
                .max(5.0f)
                .defaultValue(origParameters.cellFunctionDefenderAgainstAttackerStrength)
                .tooltip("如果被攻击的细胞与防御器细胞相连，或其本身就是防御器细胞，攻击强度将按此系数降低。"),
            parameters.cellFunctionDefenderAgainstAttackerStrength);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("反注入器强度")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(1.0f)
                .max(5.0f)
                .defaultValue(origParameters.cellFunctionDefenderAgainstInjectorStrength)
                .tooltip("如果构造器细胞被注入器攻击且与防御器细胞相连，注入持续时间将按此"
                         "系数增加。"),
            parameters.cellFunctionDefenderAgainstInjectorStrength);
    }
    AlienImGui::EndTreeNode();

    /**
     * Injector
     */
    if (AlienImGui::BeginTreeNode(AlienImGui::TreeNodeParameters().name("细胞功能：注入器"))) {
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("注入半径")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(0.1f)
                .max(4.0f)
                .defaultValue(origParameters.cellFunctionInjectorRadius)
                .tooltip("注入器细胞能够感染另一个细胞的最大距离。"),
            parameters.cellFunctionInjectorRadius);
        AlienImGui::InputIntColorMatrix(
            AlienImGui::InputIntColorMatrixParameters()
                .name("注入时间")
                .logarithmic(true)
                .max(100000)
                .textWidth(RightColumnWidth)
                .defaultValue(toVector<MAX_COLORS, MAX_COLORS>(origParameters.cellFunctionInjectorDurationColorMatrix))
                .tooltip("注入器细胞感染另一个细胞所需的激活次数。一次激活通常需要 6 个时间步。行"
                         "号决定注入器细胞的颜色，列号对应被感染细胞的颜色。"),
            parameters.cellFunctionInjectorDurationColorMatrix);
    }
    AlienImGui::EndTreeNode();

    /**
     * Muscle
     */
    if (AlienImGui::BeginTreeNode(AlienImGui::TreeNodeParameters().name("细胞功能：肌肉"))) {
        AlienImGui::Checkbox(
            AlienImGui::CheckboxParameters()
                .name("朝目标移动")
                .textWidth(RightColumnWidth)
                .defaultValue(origParameters.cellFunctionMuscleMovementTowardTargetedObject)
                .tooltip("如果激活，处于移动模式的肌肉细胞仅当触发信号来自已锁定某个对象的传感器细胞时"
                         "才会移动。输入中指定的角度被解释为相对于目标的角度。"),
            parameters.cellFunctionMuscleMovementTowardTargetedObject);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("能量消耗")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(0)
                .max(5.0f)
                .format("%.5f")
                .logarithmic(true)
                .defaultValue(origParameters.cellFunctionMuscleEnergyCost)
                .tooltip("细胞每次肌肉动作时以发射能量粒子的形式损失的能量。"),
            parameters.cellFunctionMuscleEnergyCost);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("移动加速度")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(0)
                .max(0.4f)
                .logarithmic(true)
                .defaultValue(origParameters.cellFunctionMuscleMovementAcceleration)
                .tooltip("肌肉细胞在激活期间能够改变其速度的最大值。此参数仅适用于"
                         "处于移动模式的肌肉细胞。"),
            parameters.cellFunctionMuscleMovementAcceleration);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("收缩与扩张增量")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(0)
                .max(0.1f)
                .defaultValue(origParameters.cellFunctionMuscleContractionExpansionDelta)
                .tooltip("肌肉细胞能够缩短或延长一个细胞连接的最大长度。此参数仅适用于"
                         "处于收缩/扩张模式的肌肉细胞。"),
            parameters.cellFunctionMuscleContractionExpansionDelta);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("弯曲角度")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(0)
                .max(10.0f)
                .defaultValue(origParameters.cellFunctionMuscleBendingAngle)
                .tooltip("肌肉细胞能够增大/减小两个细胞连接之间夹角的最大值。此参数"
                         "仅适用于处于弯曲模式的肌肉细胞。"),
            parameters.cellFunctionMuscleBendingAngle);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("弯曲加速度")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(0)
                .max(0.5f)
                .defaultValue(origParameters.cellFunctionMuscleBendingAcceleration)
                .tooltip("肌肉细胞在弯曲动作期间能够改变其速度的最大值。此参数"
                         "仅适用于处于弯曲模式的肌肉细胞。"),
            parameters.cellFunctionMuscleBendingAcceleration);
    }
    AlienImGui::EndTreeNode();

    /**
     * Sensor
     */
    if (AlienImGui::BeginTreeNode(AlienImGui::TreeNodeParameters().name("细胞功能：传感器"))) {
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("半径")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(10.0f)
                .max(800.0f)
                .defaultValue(origParameters.cellFunctionSensorRange)
                .tooltip("传感器细胞能够探测质量密集区域的最大半径。"),
            parameters.cellFunctionSensorRange);
    }
    AlienImGui::EndTreeNode();

    /**
     * Transmitter
     */
    if (AlienImGui::BeginTreeNode(AlienImGui::TreeNodeParameters().name("细胞功能：传输器"))) {
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("能量分配半径")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(0)
                .max(5.0f)
                .defaultValue(origParameters.cellFunctionTransmitterEnergyDistributionRadius)
                .tooltip("传输器细胞将其额外能量传递给附近传输器或构造器细胞的最大距离。"),
            parameters.cellFunctionTransmitterEnergyDistributionRadius);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("能量分配值")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(0)
                .max(20.0f)
                .defaultValue(origParameters.cellFunctionTransmitterEnergyDistributionValue)
                .tooltip("传输器细胞能够传递给附近传输器或构造器细胞或相连细胞的能量量。"),
            parameters.cellFunctionTransmitterEnergyDistributionValue);
        AlienImGui::Checkbox(
            AlienImGui::CheckboxParameters()
                .name("仅在同一有机体内分配能量")
                .textWidth(RightColumnWidth)
                .defaultValue(origParameters.cellFunctionTransmitterEnergyDistributionSameCreature)
                .tooltip("如果激活，传输器细胞只能将能量传递给属于同一有机体的附近细胞。"),
            parameters.cellFunctionTransmitterEnergyDistributionSameCreature);
    }
    AlienImGui::EndTreeNode();

    /**
     * Reconnector
     */
    if (AlienImGui::BeginTreeNode(AlienImGui::TreeNodeParameters().name("细胞功能：重连器"))) {
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("半径")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(0.0f)
                .max(3.0f)
                .defaultValue(origParameters.cellFunctionReconnectorRadius)
                .tooltip("重连器细胞能够建立或摧毁与其他细胞连接的最大半径。"),
            parameters.cellFunctionReconnectorRadius);
    }
    AlienImGui::EndTreeNode();

    /**
     * Detonator
     */
    if (AlienImGui::BeginTreeNode(AlienImGui::TreeNodeParameters().name("细胞功能：引爆器"))) {
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("爆炸半径")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(0.0f)
                .max(10.0f)
                .defaultValue(origParameters.cellFunctionDetonatorRadius)
                .tooltip("爆炸的半径。"),
            parameters.cellFunctionDetonatorRadius);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("连锁爆炸概率")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(0.0f)
                .max(1.0f)
                .defaultValue(origParameters.cellFunctionDetonatorChainExplosionProbability)
                .tooltip("一个引爆器的爆炸触发爆炸半径内其他引爆器爆炸的概率。"),
            parameters.cellFunctionDetonatorChainExplosionProbability);
    }
    AlienImGui::EndTreeNode();

    /**
     * Expert settings: Advanced absorption control
     */
    if (AlienImGui::BeginTreeNode(AlienImGui::TreeNodeParameters()
                                      .name("专家设置：高级能量吸收控制")
                                      .visible(parameters.features.advancedAbsorptionControl)
                                      .blinkWhenActivated(true))) {
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("低基因组复杂度惩罚")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(0)
                .max(1.0f)
                .format("%.2f")
                .defaultValue(origParameters.baseValues.radiationAbsorptionLowGenomeComplexityPenalty)
                .tooltip(Const::ParameterRadiationAbsorptionLowGenomeComplexityPenaltyTooltip),
            parameters.baseValues.radiationAbsorptionLowGenomeComplexityPenalty);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("低连接数惩罚")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(0)
                .max(5.0f)
                .format("%.1f")
                .defaultValue(origParameters.radiationAbsorptionLowConnectionPenalty)
                .tooltip("增大此参数时，连接数较少的细胞将从入射能量粒子中吸收"
                         "更少的能量。"),
            parameters.radiationAbsorptionLowConnectionPenalty);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("高速度惩罚")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(0)
                .max(30.0f)
                .logarithmic(true)
                .format("%.2f")
                .defaultValue(origParameters.radiationAbsorptionHighVelocityPenalty)
                .tooltip("增大此参数时，快速移动的细胞将从入射能量粒子中吸收更少的能量。"),
            parameters.radiationAbsorptionHighVelocityPenalty);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("低速度惩罚")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(0)
                .max(1.0f)
                .format("%.2f")
                .defaultValue(origParameters.baseValues.radiationAbsorptionLowVelocityPenalty)
                .tooltip("增大此参数时，缓慢移动的细胞将从入射能量粒子中吸收更少的能量。"),
            parameters.baseValues.radiationAbsorptionLowVelocityPenalty);
    }
    AlienImGui::EndTreeNode();

    /**
     * Expert settings: Advanced attacker control
     */
    if (AlienImGui::BeginTreeNode(AlienImGui::TreeNodeParameters()
                                      .name("专家设置：高级攻击器控制")
                                      .visible(parameters.features.advancedAttackerControl)
                                      .blinkWhenActivated(true))) {
        AlienImGui::InputFloatColorMatrix(
            AlienImGui::InputFloatColorMatrixParameters()
                .name("同种突变体保护")
                .textWidth(RightColumnWidth)
                .min(0)
                .max(1.0f)
                .defaultValue(toVector<MAX_COLORS, MAX_COLORS>(origParameters.cellFunctionAttackerSameMutantPenalty))
                .tooltip("此参数越大，攻击具有相同突变 id 的有机体时能获得的能量就越少。"),
            parameters.cellFunctionAttackerSameMutantPenalty);
        AlienImGui::InputFloatColorMatrix(
            AlienImGui::InputFloatColorMatrixParameters()
                .name("新复杂突变体保护")
                .textWidth(RightColumnWidth)
                .min(0)
                .max(1.0f)
                .defaultValue(toVector<MAX_COLORS, MAX_COLORS>(origParameters.baseValues.cellFunctionAttackerNewComplexMutantPenalty))
                .tooltip("较高的值可保护具有相同或更高基因组复杂度的新突变体免受攻击。"),
            parameters.baseValues.cellFunctionAttackerNewComplexMutantPenalty);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("传感器探测系数")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(0)
                .max(1.0f)
                .defaultValue(origParameters.cellFunctionAttackerSensorDetectionFactor)
                .tooltip("此参数控制目标是否必须先被传感器探测到才能被攻击。此"
                         "值越大，如果目标尚未被探测到，攻击时能获得的能量就越少。为此，攻击器"
                         "细胞会查找相连（或连续相连）的传感器细胞，以查看它们上次探测到了哪些细胞网络，"
                         "并将其与被攻击的目标进行比较。"),
            parameters.cellFunctionAttackerSensorDetectionFactor);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("几何结构惩罚")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(0)
                .max(5.0f)
                .defaultValue(origParameters.baseValues.cellFunctionAttackerGeometryDeviationExponent)
                .tooltip("此值越大，如果被攻击细胞的局部"
                         "几何结构与攻击细胞不匹配，细胞从攻击中获得的能量就越少。"),
            parameters.baseValues.cellFunctionAttackerGeometryDeviationExponent);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("连接数不匹配惩罚")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(0)
                .max(1.0f)
                .defaultValue(origParameters.baseValues.cellFunctionAttackerConnectionsMismatchPenalty)
                .tooltip("此参数越大，攻击包含更多连接的细胞就越困难。"),
            parameters.baseValues.cellFunctionAttackerConnectionsMismatchPenalty);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("颜色不均匀性系数")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(0)
                .max(2.0f)
                .defaultValue(origParameters.cellFunctionAttackerColorInhomogeneityFactor)
                .tooltip("如果被攻击的细胞与不同颜色的细胞相连，此系数会影响所捕获能量的大小。"),
            parameters.cellFunctionAttackerColorInhomogeneityFactor);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("能量分配半径")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(0)
                .max(5.0f)
                .defaultValue(origParameters.cellFunctionAttackerEnergyDistributionRadius)
                .tooltip("攻击器细胞将攻击期间捕获的能量传递给附近传输器或"
                         "构造器细胞的最大距离。"),
            parameters.cellFunctionAttackerEnergyDistributionRadius);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("能量分配值")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(0)
                .max(20.0f)
                .defaultValue(origParameters.cellFunctionAttackerEnergyDistributionValue)
                .tooltip("攻击器细胞能够传递给附近传输器或构造器细胞或相连细胞的能量量。"),
            parameters.cellFunctionAttackerEnergyDistributionValue);
    }
    AlienImGui::EndTreeNode();

    /**
     * Expert settings: Cell color transition rules
     */
    if (AlienImGui::BeginTreeNode(AlienImGui::TreeNodeParameters()
                                      .name("专家设置：细胞颜色转换规则")
                                      .visible(parameters.features.cellColorTransitionRules)
                                      .blinkWhenActivated(true))) {
        for (int color = 0; color < MAX_COLORS; ++color) {
            ImGui::PushID(color);
            auto widgetParameters = AlienImGui::InputColorTransitionParameters()
                                        .textWidth(RightColumnWidth)
                                        .color(color)
                                        .defaultTargetColor(origParameters.baseValues.cellColorTransitionTargetColor[color])
                                        .defaultTransitionAge(origParameters.baseValues.cellColorTransitionDuration[color])
                                        .logarithmic(true)
                                        .infinity(true);
            if (0 == color) {
                widgetParameters.name("目标颜色与持续时间")
                    .tooltip("可以定义描述细胞颜色如何随时间变化的规则。为此，可为每种细胞颜色"
                             "定义一个后续"
                             "颜色。此外，还须指定持续时间，用于定义对应"
                             "颜色保持多少个时间步。");
            }
            AlienImGui::InputColorTransition(
                widgetParameters, color, parameters.baseValues.cellColorTransitionTargetColor[color], parameters.baseValues.cellColorTransitionDuration[color]);
            ImGui::PopID();
        }
    }
    AlienImGui::EndTreeNode();

    /**
     * Expert settings: Cell age limiter
     */
    if (AlienImGui::BeginTreeNode(
            AlienImGui::TreeNodeParameters().name("专家设置：细胞年龄限制器").visible(parameters.features.cellAgeLimiter).blinkWhenActivated(true))) {
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("最大非活动细胞年龄")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(1.0f)
                .max(10000000.0f)
                .format("%.0f")
                .logarithmic(true)
                .infinity(true)
                .disabledValue(parameters.baseValues.cellInactiveMaxAge)
                .defaultEnabledValue(&origParameters.cellInactiveMaxAgeActivated)
                .defaultValue(origParameters.baseValues.cellInactiveMaxAge)
                .tooltip("在此可设置某个细胞的最大年龄，该细胞自身或其邻居的功能均未被触发。处于"
                         "“建造中”状态的细胞不受此选项影响。"),
            parameters.baseValues.cellInactiveMaxAge,
            &parameters.cellInactiveMaxAgeActivated);
        AlienImGui::SliderInt(
            AlienImGui::SliderIntParameters()
                .name("最大新生细胞年龄")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(1)
                .max(10000000)
                .logarithmic(true)
                .infinity(true)
                .disabledValue(parameters.cellEmergentMaxAge)
                .defaultEnabledValue(&origParameters.cellEmergentMaxAgeActivated)
                .defaultValue(origParameters.cellEmergentMaxAge)
                .tooltip("可在此设置由能量粒子产生的细胞的最大年龄。"),
            parameters.cellEmergentMaxAge,
            &parameters.cellEmergentMaxAgeActivated);
        AlienImGui::Checkbox(
            AlienImGui::CheckboxParameters()
                .name("建造后重置年龄")
                .textWidth(RightColumnWidth)
                .defaultValue(origParameters.cellResetAgeAfterActivation)
                .tooltip("如果激活此选项，细胞所在细胞网络的建造完成后，"
                         "即细胞状态从“建造中”变为“就绪”时，细胞的年龄将重置为 0。如果设置了较低的"
                         "“最大"
                         "非活动细胞年龄”，此选项特别有用，因为正在建造中的细胞网络处于非活动状态，"
                         "如果其建造耗时过长，可能会在完成后立即死亡。"),
            parameters.cellResetAgeAfterActivation);
        AlienImGui::SliderInt(
            AlienImGui::SliderIntParameters()
                .name("最大年龄平衡")
                .textWidth(RightColumnWidth)
                .logarithmic(true)
                .min(1000)
                .max(1000000)
                .disabledValue(&parameters.cellMaxAgeBalancerInterval)
                .defaultEnabledValue(&origParameters.cellMaxAgeBalancer)
                .defaultValue(&origParameters.cellMaxAgeBalancerInterval)
                .tooltip("定期调整最大年龄。它会为复制器数量最少的"
                         "细胞颜色提高最大年龄。"
                         "反之，复制器数量最多的细胞颜色的最大年龄将被降低。"),
            &parameters.cellMaxAgeBalancerInterval,
            &parameters.cellMaxAgeBalancer);
    }
    AlienImGui::EndTreeNode();

    /**
     * Expert settings: Cell glow
     */
    if (AlienImGui::BeginTreeNode(
            AlienImGui::TreeNodeParameters().name("专家设置：细胞辉光").visible(parameters.features.cellGlow).blinkWhenActivated(true))) {
        AlienImGui::Switcher(
            AlienImGui::SwitcherParameters()
                .name("着色")
                .textWidth(RightColumnWidth)
                .defaultValue(origParameters.cellGlowColoring)
                .values(
                    {"能量",
                     "标准细胞颜色",
                     "突变体",
                     "突变体与细胞功能",
                     "细胞状态",
                     "基因组复杂度",
                     "单一细胞功能",
                     "所有细胞功能"})
                .tooltip(Const::ColoringParameterTooltip),
            parameters.cellGlowColoring);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("半径")
                .textWidth(RightColumnWidth)
                .min(1.0f)
                .max(8.0f)
                .defaultValue(&origParameters.cellGlowRadius)
                .tooltip("辉光的半径。请注意，较大的半径会影响性能。"),
            &parameters.cellGlowRadius);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("强度")
                .textWidth(RightColumnWidth)
                .min(0)
                .max(1.0f)
                .defaultValue(&origParameters.cellGlowStrength)
                .tooltip("辉光的强度。"),
            &parameters.cellGlowStrength);
    }
    AlienImGui::EndTreeNode();

    /**
     * Expert settings: Customize deletion mutations
     */
    if (AlienImGui::BeginTreeNode(AlienImGui::TreeNodeParameters()
                                      .name("专家设置：自定义删除突变")
                                      .visible(parameters.features.customizeDeletionMutations)
                                      .blinkWhenActivated(true))) {
        AlienImGui::SliderInt(
            AlienImGui::SliderIntParameters()
                .name("最小大小")
                .textWidth(RightColumnWidth)
                .min(0)
                .max(1000)
                .logarithmic(true)
                .defaultValue(&origParameters.cellCopyMutationDeletionMinSize)
                .tooltip("在此确定删除突变所能产生的基因组（基于编码细胞数量）的最小大小。默认"
                         "为 0。"),
            &parameters.cellCopyMutationDeletionMinSize);
    }
    AlienImGui::EndTreeNode();

    /**
     * Expert settings: Customize neuron mutations
     */
    if (AlienImGui::BeginTreeNode(AlienImGui::TreeNodeParameters()
                                      .name("专家设置：自定义神经元突变")
                                      .visible(parameters.features.customizeNeuronMutations)
                                      .blinkWhenActivated(true))) {
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("受影响的权重")
                .textWidth(RightColumnWidth)
                .min(0.0f)
                .max(1.0f)
                .format("%.3f")
                .defaultValue(&origParameters.cellCopyMutationNeuronDataWeight)
                .tooltip("一次神经元突变中，细胞神经网络内被改变的权重所占比例。默认为 0.2。"),
            &parameters.cellCopyMutationNeuronDataWeight);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("受影响的偏置")
                .textWidth(RightColumnWidth)
                .min(0.0f)
                .max(1.0f)
                .format("%.3f")
                .defaultValue(&origParameters.cellCopyMutationNeuronDataBias)
                .tooltip("一次神经元突变中，细胞神经网络内被改变的偏置所占比例。默认为 0.2。"),
            &parameters.cellCopyMutationNeuronDataBias);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("受影响的激活函数")
                .textWidth(RightColumnWidth)
                .min(0.0f)
                .max(1.0f)
                .format("%.3f")
                .defaultValue(&origParameters.cellCopyMutationNeuronDataActivationFunction)
                .tooltip("一次神经元突变中，细胞神经网络内被改变的激活函数所占比例。默认为 0.05。"),
            &parameters.cellCopyMutationNeuronDataActivationFunction);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("强化系数")
                .textWidth(RightColumnWidth)
                .min(1.0f)
                .max(1.2f)
                .format("%.3f")
                .defaultValue(&origParameters.cellCopyMutationNeuronDataReinforcement)
                .tooltip("当神经网络的权重或偏置被突变调整时，它可以被强化、削弱或按一个偏移量平移。"
                         "在此定义用于强化的系数。默认为 1.05。"),
            &parameters.cellCopyMutationNeuronDataReinforcement);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("衰减系数")
                .textWidth(RightColumnWidth)
                .min(1.0f)
                .max(1.2f)
                .format("%.3f")
                .defaultValue(&origParameters.cellCopyMutationNeuronDataDamping)
                .tooltip("当神经网络的权重或偏置被突变调整时，它可以被强化、削弱或按一个偏移量平移。"
                         "在此定义用于削弱的系数。默认为 1.05。"),
            &parameters.cellCopyMutationNeuronDataDamping);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("偏移量")
                .textWidth(RightColumnWidth)
                .min(0.0f)
                .max(0.2f)
                .format("%.3f")
                .defaultValue(&origParameters.cellCopyMutationNeuronDataOffset)
                .tooltip("当神经网络的权重或偏置被突变调整时，它可以被强化、削弱或按一个偏移量平移。"
                         "在此定义用于偏移的数值。默认为 0.05。"),
            &parameters.cellCopyMutationNeuronDataOffset);
    }
    AlienImGui::EndTreeNode();

    /**
     * Expert settings: External energy control
     */
    if (AlienImGui::BeginTreeNode(AlienImGui::TreeNodeParameters()
                                      .name("专家设置：外部能量控制")
                                      .visible(parameters.features.externalEnergyControl)
                                      .blinkWhenActivated(true))) {
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("外部能量总量")
                .textWidth(RightColumnWidth)
                .min(0.0f)
                .max(100000000.0f)
                .format("%.0f")
                .logarithmic(true)
                .infinity(true)
                .defaultValue(&origParameters.externalEnergy)
                .tooltip("此参数可用于设置外部能量池的能量总量。此类能量随后可以"
                         "按一定速率传递给所有构造器细胞（参见流入设置）。\n\n提示：可以通过在按住 CTRL 的"
                         "同时点击滑块来显式输入数值。\n\n警告：过多的外部能量可能导致"
                         "细胞的大量增殖，并减慢甚至使模拟崩溃。"),
            &parameters.externalEnergy);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("流入")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(0.0f)
                .max(1.0f)
                .format("%.5f")
                .logarithmic(true)
                .defaultValue(origParameters.externalEnergyInflowFactor)
                .tooltip("可在此指定传递给构造器细胞的能量比例。\n\n例如，值为 0.05 表示"
                         "每当"
                         "构造器细胞尝试建造一个新细胞时，所需能量的 5% 会从外部能量"
                         "源免费传递过来。"),
            parameters.externalEnergyInflowFactor);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("条件流入")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(0.00f)
                .max(1.0f)
                .format("%.5f")
                .defaultValue(origParameters.externalEnergyConditionalInflowFactor)
                .tooltip("可在此指定当构造器细胞能够为建造过程提供剩余能量时，传递给它们的能量比例。"
                         "\n\n例如，值为 0.6 表示构造器细胞会从外部能量源免费获得"
                         "建造新细胞所需能量的 60%。但它必须自行提供所需能量的 40%。"
                         "否则不会传递任何能量。"),
            parameters.externalEnergyConditionalInflowFactor);
        AlienImGui::Checkbox(
            AlienImGui::CheckboxParameters()
                .name("仅向非复制器流入")
                .textWidth(RightColumnWidth)
                .defaultValue(origParameters.externalEnergyInflowOnlyForNonSelfReplicators)
                .tooltip("如果激活，外部能量只能传递给非自复制器的构造器细胞。"
                         "此选项可用于促进额外身体部位的进化。"),
            parameters.externalEnergyInflowOnlyForNonSelfReplicators);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("回流")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(0.0f)
                .max(1.0f)
                .defaultValue(origParameters.externalEnergyBackflowFactor)
                .tooltip("从模拟回流到外部能量池的能量比例。每当细胞损失能量"
                         "或死亡时，都会从中取走一部分能量。其余"
                         "部分能量留在模拟中，并将用于创建一个新的能量粒子。"),
            parameters.externalEnergyBackflowFactor);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("回流上限")
                .textWidth(RightColumnWidth)
                .min(0.0f)
                .max(100000000.0f)
                .format("%.0f")
                .logarithmic(true)
                .infinity(true)
                .defaultValue(&origParameters.externalEnergyBackflowLimit)
                .tooltip("只有当外部能量总量低于此值时，模拟中的能量才能回流到外部能量池中。"),
            &parameters.externalEnergyBackflowLimit);
    }
    AlienImGui::EndTreeNode();

    /**
     * Expert settings: Genome complexity measurement
     */
    if (AlienImGui::BeginTreeNode(AlienImGui::TreeNodeParameters()
                                      .name("专家设置：基因组复杂度测量")
                                      .visible(parameters.features.genomeComplexityMeasurement)
                                      .blinkWhenActivated(true))) {
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("大小系数")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(0.0f)
                .max(1.0f)
                .format("%.2f")
                .defaultValue(origParameters.genomeComplexitySizeFactor)
                .tooltip("此参数控制基因组中编码细胞的数量如何影响其复杂度的计算。"),
            parameters.genomeComplexitySizeFactor);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("分支系数")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(0.0f)
                .max(20.0f)
                .format("%.2f")
                .defaultValue(origParameters.genomeComplexityRamificationFactor)
                .tooltip("通过此参数，细胞结构相对于基因组的分支数量会被纳入"
                         "基因组复杂度的计算。例如，包含许多子基因组或许多建造分支的基因组"
                         "将具有较高的复杂度值。"),
            parameters.genomeComplexityRamificationFactor);
        AlienImGui::SliderInt(
            AlienImGui::SliderIntParameters()
                .name("深度级别")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(1)
                .max(20)
                .infinity(true)
                .defaultValue(origParameters.genomeComplexityDepthLevel)
                .tooltip("这允许指定复杂度计算应进行到子基因组的哪一级别。例如，"
                         "值为 2 表示除主基因组外，子基因组和子子基因组也会被纳入考量。"),
            parameters.genomeComplexityDepthLevel);
        AlienImGui::SliderFloat(
            AlienImGui::SliderFloatParameters()
                .name("神经元系数")
                .textWidth(RightColumnWidth)
                .colorDependence(true)
                .min(0.0f)
                .max(4.0f)
                .format("%.2f")
                .defaultValue(origParameters.genomeComplexityNeuronFactor)
                .tooltip("此参数将基因组中编码的神经元数量纳入复杂度值的计算。"),
            parameters.genomeComplexityNeuronFactor);
    }
    AlienImGui::EndTreeNode();

    /**
     * Expert settings: Legacy behavior
     */
    if (AlienImGui::BeginTreeNode(
            AlienImGui::TreeNodeParameters().name("专家设置：旧版行为").visible(parameters.features.legacyModes).blinkWhenActivated(true))) {
        AlienImGui::Checkbox(
            AlienImGui::CheckboxParameters()
                .name("从相邻传感器获取角度")
                .textWidth(RightColumnWidth)
                .defaultValue(origParameters.legacyCellFunctionMuscleMovementAngleFromSensor)
                .tooltip("此参数改变“朝目标移动”参数的行为。如果激活，肌肉细胞会直接从已先前探测到目标的"
                         "相连（或连续相连）传感器细胞获取"
                         "移动角度（旧版行为）。如果禁用，输入信号只需来自传感器细胞，而无须相邻（新"
                         "版行为）。"),
            parameters.legacyCellFunctionMuscleMovementAngleFromSensor);
    }
    AlienImGui::EndTreeNode();

    SimulationParametersValidationService::get().validateAndCorrect(parameters);

    if (parameters != lastParameters) {
        _simulationFacade->setSimulationParameters(parameters, SimulationParametersUpdateConfig::AllExceptChangingPositions);
    }
}

std::string _SimulationParametersBaseWidgets::getLocationName()
{
    return "“基础”的模拟参数";
}

int _SimulationParametersBaseWidgets::getLocationIndex() const
{
    return 0;
}

void _SimulationParametersBaseWidgets::setLocationIndex(int locationIndex)
{
    // do nothing
}
