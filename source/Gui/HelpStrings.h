#pragma once

#include <string>
#include <vector>

#include "Fonts/IconsFontAwesome5.h"

#include "EngineInterface/CellFunctionConstants.h"

namespace Const
{
    std::string const GeneralInformation =
        "请确认以下事项：\n\n1) 你拥有一块计算能力 6.0 或更高的 NVIDIA 显卡（例如 "
        "GeForce 10 系列）。\n\n2) 你已安装最新的 NVIDIA 显卡驱动。\n\n3) 安装"
        "目录（包括其上级目录）的名称不应包含非英文字符。如果不满足这一点，"
        "请将 ALIEN 重新安装到合适的目录，不要手动移动文件。如果你使用 Windows，还请确保以一个"
        "不包含非英文字符的 Windows 用户帐户安装 ALIEN。如果不是这样，可以新建一个 Windows 用户来解决该问题。\n\n4) ALIEN 需要对其自身"
        "目录拥有"
        "写入权限，通常情况下应该已满足。\n\n5) 如果你有多块显卡，请检查你的主显示器是否"
        "连接到支持 CUDA 的那块显卡。ALIEN 使用同一块显卡进行计算和渲染，并会选择"
        "计算能力最高的那一块。\n\n6) 如果你同时拥有集成显卡和独立显卡，请确保 alien 可执行文件"
        "已配置为使用你的高性能显卡。在 Windows 上，你需要进入“图形设置”，将 'alien.exe' 添加到列表中，点击"
        "“选项”，然后选择“高性能”。\n\n如果不满足这些条件，ALIEN 可能会意外崩溃。\n\n"
        "如果这些条件都已满足但错误仍然发生，请使用命令行参数 '-d' 启动 ALIEN，尝试复现错误，"
        "然后在 https://github.com/chrxh/alien/issues 创建一个 GitHub issue 并附上 log.txt。";

    std::string const NotAllowedCharacters = "你的输入包含不允许使用的字符。";

    std::string const NeuronTooltip =
        "此功能为细胞配备一个包含 8 个神经元的小型网络，具有 8x8 个可配置权重、8 个偏置值以及激活函数。它会处理"
        "通道 #0 到 #7 的输入，并将结果输出到这些通道。更准确地说，每个神经元的输出按如下公式计算：\noutput_j := "
        "sigma(sum_i (input_i * weight_ji) + bias_j)，\n其中 sigma 表示激活函数（提供多种可选项）。";

    std::string const TransmitterTooltip =
        "传输器细胞用于运输能量。例如，这对于为构造器细胞供能或支援受到攻击的细胞非常重要。能量运输的工作方式如下："
        "细胞会收集自身及其直接相连细胞的一部分多余能量，并将其转移给附近的其他"
        "细胞。当一个细胞的能量超过设定的正常值时，即拥有多余能量（参见"
        "“细胞生命周期”中的模拟参数“正常能量”）。传输器细胞不需要被激活，但它们可以传递"
        "从输入接收到的信号。";

    std::string const ConstructorTooltip =
        "构造器细胞会根据其所含的基因组构建一个细胞网络。构建过程逐个细胞进行，"
        "每生成一个新细胞都需要能量。一旦生成新细胞，它便会连接到已经构建好的"
        "细胞网络上。\n\n" ICON_FA_CHEVRON_RIGHT " 输入通道 #0：abs(value) > 阈值 时激活构造器（仅在"
        "“手动”模式下需要）\n\n" ICON_FA_CHEVRON_RIGHT " 输出通道 #0：0（无法构造下一个细胞，例如能量不足、所需"
        "连接检查未通过、完整性检查未通过），1（下一个细胞构建成功）";

    std::string const SensorTooltip =
        "传感器细胞会扫描其环境，寻找特定颜色细胞的聚集，并提供到"
        "最近匹配目标的距离和角度。\n\n" ICON_FA_CHEVRON_RIGHT " 输入通道 #0：abs(value) > 阈值 时激活传感器\n\n" ICON_FA_CHEVRON_RIGHT " 输出通道 #0："
        "0（无匹配）或 1（有匹配）\n\n" ICON_FA_CHEVRON_RIGHT " 输出通道 #1：最近一次匹配的密度\n\n" ICON_FA_CHEVRON_RIGHT " 输出通道 #2：最近一次匹配的"
        "距离（0 = 很远，1 = 很近）\n\n" ICON_FA_CHEVRON_RIGHT " 输出通道 #3：最近一次匹配的角度";

    std::string const NerveTooltip =
        "默认情况下，神经细胞会转发来自相连细胞的信号（如果"
        "有多个这样的细胞则会将其求和），从而直接作为输入提供给其他细胞。除此之外，还可以指定"
        "它在通道 #0 中按固定间隔生成信号。这可用于触发其他传感器细胞、"
        "攻击器细胞等。";

    std::string const AttackerTooltip =
        "攻击器细胞会攻击来自其他细胞网络（具有不同生物体 id）的周围细胞，从中"
        "窃取能量。所获得的能量随后会在自身的细胞网络中分配。\n\n" ICON_FA_CHEVRON_RIGHT " 输入通道 #0：abs(value) > 阈值 时激活"
        "攻击器\n\n" ICON_FA_CHEVRON_RIGHT " 输出通道 #0：与所获能量成正比的数值";

    std::string const InjectorTooltip =
        "注入器细胞可以用自己的基因组覆盖其他构造器或注入器细胞的基因组。为此，它们需要被激活、"
        "在目标细胞附近停留一定的最短时长；并且，若目标是构造器细胞，其构建过程"
        "必须尚未开始。\n\n" ICON_FA_CHEVRON_RIGHT " 输入通道 #0：abs(value) > 阈值 时激活注入器\n\n" ICON_FA_CHEVRON_RIGHT
        " 输出通道 #0：0（未找到细胞）或 1（注入进行中或已完成）";

    std::string const MuscleTooltip =
        "肌肉细胞可根据输入和配置执行不同的运动与变形。\n\n" ICON_FA_CHEVRON_RIGHT " 输入通道 "
        "#0：运动、弯曲或伸展/收缩的强度。负号表示相反的"
        "动作。\n\n" ICON_FA_CHEVRON_RIGHT " 输入通道 #1：此通道仅用于弯曲产生的加速度。如果通道 #1 的符号"
        "与通道 #0 的符号不同，弯曲过程中将不会获得加速度。\n\n " ICON_FA_CHEVRON_RIGHT
        " 输入通道 #3：此通道用于运动模式下的肌肉。它编码运动相对于"
        "所检测目标（如果启用了参数“朝目标移动”）或相对于发出输入信号的相邻细胞方向"
        "（如果禁用了参数“朝目标移动”）的相对角度。在前一种情况下，该目标必须已被发出输入信号的传感器细胞"
        "锁定（该目标不必是相邻细胞）。-0.5 对应 -180 度，+0.5 对应 +180 度。";

    std::string const DefenderTooltip =
        "防御器细胞不需要被激活。它的存在会削弱涉及攻击器细胞的敌方攻击"
        "强度，或延长注入器细胞的注入时长。";

    std::string const ReconnectorTooltip =
        "重连器细胞可以与另一个具有指定颜色的细胞（具有不同生物体 id）建立或断开连接。 \n\n" ICON_FA_CHEVRON_RIGHT
        " 输入通道 #0：value > 阈值 触发与附近细胞建立连接，value < -阈值 触发断开连接\n\n" ICON_FA_CHEVRON_RIGHT
        " 输出通道 #0：0（未建立/断开连接）或 1（已建立/断开连接）";

    std::string const DetonatorTooltip = "引爆器细胞在通道 #0 上收到 abs(value) > 阈值 的输入时会被激活。随后其计数器"
                                         "会在每次执行后递减，直到归零。此后引爆器细胞将发生爆炸，周围细胞会被高度加速。";

    std::string const CellFunctionTooltip =
        "细胞可以拥有特定的功能，使其能够感知环境、处理信息或"
        "采取行动。所有细胞功能的共同点是：它们从相连细胞中获取输入，前提是这些细胞的执行编号与当前细胞的输入"
        "执行编号相匹配。为此，这些细胞的每个通道 #0 到 #7 会被求和，结果写入"
        "当前细胞对应的通道 #0 到 #7。特别地，如果只有一个输入细胞，其信号会被直接转发。在"
        "细胞功能执行之后，部分通道会被相应细胞功能的输出覆盖。\n\n重要提示：如果"
        "你选择了某个细胞功能，此提示将会更新，以提供更具体的信息。 ";

    std::string const GenomeColorTooltip =
        "此属性定义细胞的颜色。它不仅仅是一个视觉标记。一方面，细胞颜色可用于定义你自己的细胞类型，"
        "并使其遵循不同的规则。为此，可以按颜色分别指定模拟参数。例如，可以"
        "定义绿色细胞特别擅长吸收能量粒子，而其他颜色的细胞更擅长攻击外来细胞。\n另一"
        "方面，细胞颜色在感知中也起作用。传感器细胞针对特定颜色，只能检测对应颜色的细胞。";

    std::string const GenomeAngleTooltip =
        "可以在此指定前驱细胞与后继细胞之间的夹角。请注意，为方便起见，此处显示的角度已偏移"
        "了 180 度。换句话说，0 值实际上对应 180 度的角度，即一段笔直的"
        "连段。";

    std::string const GenomeEnergyTooltip =
        "细胞在创建后应获得的能量。此值越大，构造器细胞为创建它所需消耗的"
        "能量就越多。";

    std::string const GenomeExecutionNumberTooltip =
        "细胞的功能可以按由此编号决定的特定顺序执行。取值范围限制在 0 到 5 之间，并"
        "遵循模 6 逻辑。例如，执行编号为 0 的细胞会在时间点 0、6、12、18 等被执行；执行编号"
        "为 1 的细胞则偏移一个单位，即在 1、7、13、19 等被执行。这种时间偏移可以实现"
        "细胞功能的协同编排。例如，需要从神经元细胞获取输入的肌肉细胞，应当在其后几个时间步执行。";

    std::string const GenomeInputExecutionNumberTooltip =
        "一个正常运作的有机体需要细胞之间相互协作。这可能涉及感知环境的传感器细胞、"
        "处理信息的神经元细胞、执行运动的肌肉细胞等等。这些不同的细胞功能往往需要输入信号并产生"
        "输出信号。细胞信号的更新过程分两步进行：\n\n1) 当一个"
        "细胞功能执行时，首先会计算输入信号。这一过程会读取所有相连细胞中"
        "“执行编号”与指定“输入执行编号”相匹配的信号，并将它们的值求和。\n\n2) 细胞功能随后执行，并可以使用"
        "计算出的信号作为输入。细胞接着以输出信号的形式提供输出。\n\n设置“输入执行编号”是可选的。如果"
        "未设置，则该细胞无法接收任何输入信号。";

    std::string const GenomeBlockOutputTooltip =
        "启用此开关后，细胞的输出将被丢弃。这会阻止任何其他细胞将其用作输入。";

    std::string const GenomeRequiredConnectionsTooltip =
        "默认情况下，基因组序列中的细胞在创建时会自动连接到属于同一基因组的所有相邻细胞。"
        "然而这可能带来一个问题：构建出的细胞需要时间才能折叠到其目标位置。如果"
        "构造器细胞当前所处的空间位置不利，新形成的细胞可能不会连接到目标细胞，"
        "例如因为距离太远。更好的做法是延迟构建过程，直到来自同一基因组的"
        "所需数量的相邻细胞处于其直接附近。可以在此选择性地设置这个细胞数量。\n 例如，“所需"
        "连接数” = 2 表示只有当至少存在 2 个已构建好的细胞"
        "（不包括前驱细胞）可供"
        "潜在连接时，待构建的细胞才会被创建。如果条件不满足，构建过程将被推迟。";

    std::string const GenomeNeuronActivationFunctionTooltip =
        "激活函数是一种映射，会作用于来自所有输入通道并"
        "考虑了权重和偏置的累加值，从而计算出神经元的输出，即 output_j = sigma(sum_i (input_i * weight_ji) + bias_j)，其中 sigma"
        " 表示激活函数。sigma 提供以下选项：\n\n" ICON_FA_CHEVRON_RIGHT
        " Sigmoid(x) := 2 / (1 + exp(x)) - 1\n\n" ICON_FA_CHEVRON_RIGHT " Binary step(x) := 当 x >= 0 时为 1，当 x < 0 时为 0\n\n" ICON_FA_CHEVRON_RIGHT
        " Identity(x) := x\n\n" ICON_FA_CHEVRON_RIGHT " Abs(x) := 当 x >= 0 时为 x，当 x < 0 时为 -x\n\n" ICON_FA_CHEVRON_RIGHT " Gaussian(x) := exp(-2 * x * x)";

    std::string const GenomeNeuronWeightAndBiasTooltip =
        "每个神经元有 8 个输入通道，并按公式 output_j = sigma((sum_i (input_i * weight_ji) + "
        "bias_j) 产生输出，其中 sigma 表示激活函数。";

    std::string const GenomeTransmitterEnergyDistributionTooltip =
        "有两种方式可以控制能量分配，可在此"
        "设置：\n\n" ICON_FA_CHEVRON_RIGHT " 相连细胞："
        "在此模式下，能量将均匀分配给所有相连及间接相连的细胞。\n\n" ICON_FA_CHEVRON_RIGHT
        " 传输器和构造器："
        "在此模式下，能量将转移给同一细胞网络内空间上邻近的构造器或其他传输器"
        "细胞。如果在一定距离上存在多个这样的传输器细胞，能量便可以传输到更远的距离，"
        "例如从攻击器细胞传输到构造器细胞。";

    std::string const GenomeConstructorActivationModeTooltip =
        "有 2 种模式可用于控制构造器细胞：\n\n" ICON_FA_CHEVRON_RIGHT " 手动：仅当"
        "通道 #0 中存在信号时才触发构建过程。\n\n" ICON_FA_CHEVRON_RIGHT " 自动：构建过程会按固定间隔自动触发，"
        "不需要通道 #0 中的信号。\n\n 在这两种情况下，如果可用能量不足以创建当前"
        "细胞，构建过程将暂停，直到下一次触发。";

    std::string const GenomeConstructorIntervalTooltip =
        "此值指定构造器细胞自动触发的时间间隔。它以 6 的倍数"
        "给出（6 是一个完整的执行周期）。也就是说，值为 1 表示构造器细胞将"
        "每 6 个时间步被激活一次。";

    std::string const GenomeConstructorOffspringActivationTime =
        "当一个细胞网络被构造器细胞完整构建后，可以设定其激活前的时间步数。在激活之前，该细胞"
        "网络处于休眠状态。当后代不应立即变得活跃时，这一点尤其有用，例如可以防止它"
        "攻击其创建者。";

    std::string const GenomeConstructorAngle1Tooltip =
        "默认情况下，当构造器细胞开始新的构建时，新细胞会创建在可用空间"
        "最大的区域。此角度指定相对该规则的偏离量。";

    std::string const GenomeConstructorAngle2Tooltip =
        "此值确定从最后构建的细胞到倒数第二个构建的细胞再到构造器细胞之间的角度。其"
        "效果在基因组编辑器的预览中观察最为清楚。";

    std::string const GenomeSensorModeTooltip =
        "传感器可在 2 种模式下工作：\n\n" ICON_FA_CHEVRON_RIGHT " 扫描周边：在此模式下，会扫描整个附近区域（通常"
        "在数百个单位的半径范围内）。扫描半径可通过模拟参数调整（参见传感器"
        "设置中的“范围”）。\n\n" ICON_FA_CHEVRON_RIGHT " 扫描特定方向：在此模式下，扫描过程被限制在某一特定方向。该"
        "方向以角度指定。";

    std::string const GenomeSensorScanAngleTooltip =
        "可以在此确定扫描过程应朝向的方向角度。角度为 0 表示"
        "扫描将沿着从输入细胞（发出输入信号的细胞）指向传感器细胞的方向进行。";

    std::string const GenomeSensorScanColorTooltip = "限制传感器，使其只扫描具有特定颜色的细胞。";

    std::string const SensorRestrictToMutantsTooltip =
        "可使用以下选项，使其只检测具有特定属性的细胞：\n\n"
        ICON_FA_CHEVRON_RIGHT" 无：不施加进一步限制。\n\n"
        ICON_FA_CHEVRON_RIGHT" 相同突变体：拥有相关基因组的细胞。\n\n"
        ICON_FA_CHEVRON_RIGHT" 其他突变体：拥有明显不同基因组的细胞。\n\n"
        ICON_FA_CHEVRON_RIGHT" 自由细胞：并非由繁殖产生，而是由能量粒子转化而来的细胞（可作为自由食物）。\n\n"
        ICON_FA_CHEVRON_RIGHT" 手工构造物：在编辑器中创建的细胞（例如墙体）。\n\n"
        ICON_FA_CHEVRON_RIGHT" 较低复杂度突变体：拥有较低复杂度基因组的细胞。复杂度的计算方式可在模拟参数的“基因组复杂度度量”专家设置中自定义。默认情况下，它是基因组中编码的细胞数量。\n\n"
        ICON_FA_CHEVRON_RIGHT" 较高复杂度突变体：拥有较高复杂度基因组的细胞。\n\n";

    std::string const GenomeSensorMinDensityTooltip =
        "搜索特定颜色细胞聚集时所需的最小密度。此值介于 0 和 1 之间，它控制传感器的"
        "灵敏度。通常，值为 0.1 时就已经能检测到极少量对应颜色的细胞。";

    std::string const GenomeSensorMinRangeTooltip = "如果启用，传感器只检测距离大于或等于指定值的对象。";
    std::string const GenomeSensorMaxRangeTooltip = "如果启用，传感器只检测距离小于或等于指定值的对象。";

    std::string const GenomeNerveGeneratePulsesTooltip = "如果启用，将按固定时间间隔在通道 #0 中生成信号。";

    std::string const GenomeNervePulseIntervalTooltip =
        "可以在此设置两次脉冲之间的间隔。它以周期为单位指定，每个周期对应 6 个时间步。";

    std::string const GenomeNerveAlternatingPulsesTooltip =
        "默认情况下，生成的脉冲在通道 #0 中为正值。当启用“交替脉冲”时，该值的"
        "符号会按特定时间间隔交替变化。例如，这可用于轻松创建用于来回运动或"
        "肌肉细胞弯曲的信号。";

    std::string const GenomeNervePulsesPerPhaseTooltip = "此值表示通道 #0 中符号改变之前的脉冲数量。";

    std::string const GenomeAttackerEnergyDistributionTooltip =
        "攻击器细胞可以通过两种不同的方式分配所获取的能量。其能量分配方式与"
        "传输器细胞类似。 \n\n" ICON_FA_CHEVRON_RIGHT " 相连细胞：在此模式下，能量将均匀分配给所有"
        "相连及间接相连的细胞。\n\n" ICON_FA_CHEVRON_RIGHT
        " 传输器和构造器：在此模式下，能量将转移给同一细胞网络内空间上邻近的构造器或其他传输器"
        "细胞。如果在一定距离上存在多个这样的传输器细胞，能量便可以传输"
        "到更远的距离，例如从攻击器细胞传输到构造器细胞。";

    std::string const GenomeInjectorModeTooltip = ICON_FA_CHEVRON_RIGHT
        " 仅空细胞：只有拥有空基因组的细胞才能被感染。当一个有机体想要"
        "将其基因组注入到自己的另一个构造器细胞（例如用于构建孢子）时，此模式很有用。在此模式下，注入过程不需要任何"
        "时间。\n\n" ICON_FA_CHEVRON_RIGHT " 所有细胞：在此模式下没有限制，例如可以感染任何其他构造器或注入器细胞。"
        "注入过程的持续时间取决于模拟参数“注入时间”。";

    std::string const GenomeMuscleModeTooltip = ICON_FA_CHEVRON_RIGHT
        " 朝传感器目标移动：如果输入信号源自一个先前已检测到目标的传感器细胞，则可执行移动。"
        "移动方向相对于目标指定。\n\n" ICON_FA_CHEVRON_RIGHT
        " 伸展与收缩：使与输入细胞之间的"
        "参考距离伸长（或收缩）。\n\n" ICON_FA_CHEVRON_RIGHT " 弯曲：增大（或减小）从肌肉细胞顺时针方向看，肌肉"
        "细胞、输入细胞与最近相连细胞之间的角度。";

    std::string const GenomeDefenderModeTooltip =
        ICON_FA_CHEVRON_RIGHT " 反攻击器：削弱敌方攻击器细胞的攻击强度\n\n" ICON_FA_CHEVRON_RIGHT
                              "反注入器：延长敌方注入器细胞的注入时长";

    std::string const GenomeReconnectorRestrictToColorTooltip = "指定要建立或断开连接的细胞颜色。";

    std::string const ReconnectorRestrictToMutantsTooltip =
        "可使用以下选项，使其只与具有特定属性的细胞建立连接：\n\n"
        ICON_FA_CHEVRON_RIGHT" 无：不施加进一步限制。\n\n"
        ICON_FA_CHEVRON_RIGHT" 相同突变体：拥有相关基因组的细胞。\n\n"
        ICON_FA_CHEVRON_RIGHT" 其他突变体：拥有明显不同基因组的细胞。\n\n"
        ICON_FA_CHEVRON_RIGHT" 自由细胞：并非由繁殖产生，而是由能量粒子转化而来的细胞（可作为自由食物）。\n\n"
        ICON_FA_CHEVRON_RIGHT" 手工构造物：在编辑器中创建的细胞（例如墙体）。\n\n"
        ICON_FA_CHEVRON_RIGHT" 较低复杂度突变体：拥有较低复杂度基因组的细胞。复杂度的计算方式可在模拟参数的“基因组复杂度度量”专家设置中自定义。默认情况下，它是基因组中编码的细胞数量。\n\n"
        ICON_FA_CHEVRON_RIGHT" 较高复杂度突变体：拥有较高复杂度基因组的细胞。\n\n";

    std::string const DetonatorStateTooltip =
        ICON_FA_CHEVRON_RIGHT " 就绪：引爆器细胞等待通道 #0 上的输入。如果 abs(value) > 阈值，引爆器将被激活。\n\n"
        ICON_FA_CHEVRON_RIGHT " 已激活：每次引爆器执行时倒计时递减，直到归零。当倒计时为 0 时，引爆器将爆炸。\n\n"
        ICON_FA_CHEVRON_RIGHT " 已爆炸：引爆器已经爆炸。";

    std::string const GenomeDetonatorCountdownTooltip = "倒计时指定引爆器爆炸之前的周期数（每周期 6 个时间步）。";

    std::string const SubGenomeTooltip =
        "如果一个构造器或注入器细胞被编码在某基因组中，该细胞本身可以包含另一个基因组。这个子基因组可以"
        "描述有机体额外的身体部位或分支等。此外，子基因组本身又可以拥有更进一步的"
        "子子基因组，依此类推。要通过点击“粘贴”在此插入子基因组，必须事先将一个基因组复制到剪贴板。"
        "这可以使用工具栏中的“复制基因组”按钮完成。该操作会将当前标签页中的整个基因组复制"
        "到剪贴板。如果你想实现自复制，则不能插入子基因组；而是要将其切换为"
        "“自复制”模式。在此模式下，构造器的子基因组指向其上层基因组。";

    std::string const GenomeGeometryTooltip =
        "基因组描述一个由相连细胞组成的网络。一方面，可以选择预定义的几何形状（例如"
        "三角形或六边形）。然后，基因组中编码的细胞会沿着该几何形状生成并适当地"
        "连接在一起。另一方面，也可以通过为每个细胞（序列中的首个和末个除外）设置前驱与"
        "后继细胞之间的角度，来定义自定义几何形状。";

    std::string const GenomeConnectionDistanceTooltip =
        "在此确定基因组序列中每个细胞与其前驱细胞之间的空间距离。";

    std::string const GenomeStiffnessTooltip = "此值设置整个所编码细胞网络的刚性。刚性决定了将细胞网络推回其"
                                               "参考构型所产生的力的大小。";

    std::string const GenomeAngleAlignmentTooltip =
        "网络中三个相连细胞构成的三元组彼此之间具有特定的空间角度。这些角度"
        "由细胞中编码的参考角度引导。通过此设置，可以选择性地指定参考角度只能"
        "是某些值的倍数。这可以提高所创建网络的稳定性，否则角度会更容易受到"
        "外部影响。此处推荐选择 60 度，因为它能够准确表示大多数几何形状。";

    std::string const GenomeNumBranchesTooltip = "指定构造器可使用多少个分支来构建细胞网络。每个分支都连接到"
                                                 "构造器细胞，并由所编码细胞网络的重复体组成。";

    std::string const GenomeRepetitionsPerBranchTooltip =
        "此值指定每次构建时，基因组中描述的细胞网络应被串接多少次。当值大于 "
        "1 时，细胞网络的几何形状必须满足某些要求（例如矩形、六边形、环形和棒棒糖形几何形状不适合"
        "串接）。也可以取无穷大值，但在启用完整性检查时不应使用（参见模拟参数）。";

    std::string const GenomeConcatenationAngle1 =
        "此值描述从后一个细胞网络的第一个细胞看过去，两个串接细胞网络之间的角度。";

    std::string const GenomeConcatenationAngle2 =
        "此值描述从前一个细胞网络的最后一个细胞看过去，两个串接细胞网络之间的角度。";

    std::string const GenomeSeparationConstructionTooltip =
        "在此可以配置：基因组中编码的细胞网络一旦完整构建后，是否应从构造器细胞上分离。"
        "禁用此属性对于编码生长型结构（例如植物类物种）或有机体身体"
        "部位很有用。";

    std::string const CellEnergyTooltip = "细胞内部能量的大小。当细胞的能量低于某个临界"
                                          "阈值时，细胞会发生衰变（参见“最小能量”模拟参数）。";

    std::string const CellStiffnessTooltip =
        "刚性决定了在发生位移后，将细胞（网络）推回其参考构型所产生的力的大小。";

    std::string const CellMaxConnectionTooltip = "一个细胞能与其他细胞形成的最大连接数。";

    std::string const CellIndestructibleTooltip =
        "当一个细胞被设为不可摧毁的墙体时，它将变得不朽、不受外力影响，但仍能进行线性运动。此外，未连接的"
        "普通细胞和能量粒子会从不可摧毁的细胞上弹开。";

    std::string const CellReferenceDistanceTooltip =
        "参考距离定义了两个相连细胞之间不产生作用力的距离。如果实际距离大于参考"
        "距离，细胞会相互吸引；如果实际距离更小，它们会相互排斥。";

    std::string const CellReferenceAngleTooltip =
        "参考角度定义了两条细胞连接之间的角度。如果实际角度更大，相连细胞上会产生切向力，"
        "倾向于减小该角度；反之，如果实际角度更小，切向力则倾向于增大该角度。借助这种力，"
        "细胞网络可以在变形后折叠回所需的形状。";

    std::string const CellAgeTooltip = "细胞的年龄，以时间步为单位。";

    std::string const CellIdTooltip = "细胞的 id 是一个唯一的 64 位数字，用于在整个世界中标识该细胞，且不可更改。此处"
                                      "以十六进制表示法显示细胞 id。";

    std::string const CellCreatureIdTooltip =
        "此值用于大致标识某个特定有机体。虽然不能保证，但两个有机体拥有不同生物体 id 的可能性非常高。";

    std::string const CellMutationIdTooltip =
        "突变 id 是用于区分突变体的值。在大多数突变之后（神经网络和细胞属性突变除外），突变 id 会发生变化。少数"
        "值具有特殊含义：\n\n" ICON_FA_CHEVRON_RIGHT " 0：此值用于手工制作的细胞，即由用户"
        "人工创建的细胞。\n\n" ICON_FA_CHEVRON_RIGHT " 1：此值用于自由细胞。自由细胞是并非由自复制"
        "过程产生，而是由能量粒子转化而来的细胞。";
    std::string const GenomeComplexityTooltip =
        "此值表示该有机体基因组的复杂度。其计算方式可在模拟参数的“基因组"
        "复杂度度量”专家设置中自定义。默认情况下，它是基因组中编码的细胞数量。";

    std::string const CellLivingStateTooltip =
        "细胞可以处于多种状态。当有机体的细胞网络正在被构建时，其细胞处于“构建中”状态。一旦细胞网络"
        "构建完成，细胞会短暂进入“激活中”状态，随后不久转入“就绪”状态。如果细胞"
        "网络正在死亡过程中，其细胞则处于“死亡中”状态。\n\n"
        "当参数“细胞死亡后果”设为“分离的有机体部分死亡”时：当一个细胞从其"
        "包含自复制构造器细胞的有机体上分离时，它处于“已分离”状态。但如果仍存在一个未死亡的、用于自复制的细胞，分离的细胞会"
        "转入“复活中”状态，并在不久后转入“就绪”状态。";

    std::string const ColoringParameterTooltip =
        "在此可以设置渲染时细胞的着色方式。 \n\n" ICON_FA_CHEVRON_RIGHT
        " 能量：细胞能量越多，显示得越亮，使用灰度表示。\n\n" ICON_FA_CHEVRON_RIGHT
        " 标准细胞颜色：每个细胞被分配 7 种默认颜色之一，此选项即按该颜色显示。 \n\n" ICON_FA_CHEVRON_RIGHT
        " 突变体：不同突变体以不同颜色表示（仅考虑较大的结构性突变，例如平移或复制"
        "突变）。\n\n" ICON_FA_CHEVRON_RIGHT " 突变体与细胞功能：突变体与细胞功能着色的组合。\n\n" ICON_FA_CHEVRON_RIGHT
        " 细胞状态：蓝色 = 就绪，绿色 = 构建中，白色 = 激活中，粉色 = 已分离，淡蓝色 = 复活中，红色 = 死亡中\n\n" ICON_FA_CHEVRON_RIGHT
        " 基因组复杂度：当参数“复杂有机体保护”启用时，攻击器细胞可以利用此属性"
        "（参见该处提示）。着色方式如下：蓝色 = 加成较低的有机体（通常基因组结构较小或较简单），红色 = 加成"
        "较大\n\n" ICON_FA_CHEVRON_RIGHT
        " 单一细胞功能：可以高亮显示某一特定类型的细胞功能，具体在下一个参数中选择。\n\n" ICON_FA_CHEVRON_RIGHT
        " 所有细胞功能：细胞按其细胞功能着色。";

    inline std::string getCellFunctionTooltip(CellFunction cellFunction)
    {
        switch (cellFunction) {
        case CellFunction_Neuron:
            return Const::NeuronTooltip;
        case CellFunction_Transmitter:
            return Const::TransmitterTooltip;
        case CellFunction_Constructor:
            return Const::ConstructorTooltip;
        case CellFunction_Sensor:
            return Const::SensorTooltip;
        case CellFunction_Nerve:
            return Const::NerveTooltip;
        case CellFunction_Attacker:
            return Const::AttackerTooltip;
        case CellFunction_Injector:
            return Const::InjectorTooltip;
        case CellFunction_Muscle:
            return Const::MuscleTooltip;
        case CellFunction_Defender:
            return Const::DefenderTooltip;
        case CellFunction_Reconnector:
            return Const::ReconnectorTooltip;
        case CellFunction_Detonator:
            return Const::DetonatorTooltip;
        default:
            return Const::CellFunctionTooltip;
        }
    };

    std::string const GenomeNumCellsRecursivelyTooltip =
        "基因组中所有编码细胞的数量，包括其子基因组、重复次数和分支数量。";

    std::string const GenomeBytesTooltip = "基因组的长度，以字节为单位。";

    std::string const GenomeGenerationTooltip = "此值表示该基因组被后代继承的次数。";

    std::string const GenomeNumCellsTooltip = "基因组中每个重复体所编码的细胞数量。此处不计入子基因组的细胞。";

    std::string const GenomeCurrentBranchTooltip = "此数值指定当前进行构建过程所在的分支。每个分支都连接到"
                                                   "构造器细胞，并由所编码细胞网络的重复体组成。";

    std::string const GenomeCurrentRepetitionTooltip =
        "基因组中编码的细胞网络可以通过指定重复次数被反复构建。"
        "此值表示当前重复体的序号。";

    std::string const GenomeCurrentCellTooltip = "基因组中下一个将被构建的细胞的序号。";

    std::string const GenomePreviewTooltip = "此处显示基因组中编码细胞的空间结构。这只是一个不使用物理引擎的"
                                             "粗略预测。";

    std::string const CellInjectorCounterTooltip =
        "当一次基因组注入开始后，每次注入器连续成功激活，计数器便会递增。一旦计数器达到"
        "特定阈值（参见“注入时间”模拟参数），注入过程即告完成。";

    std::string const CellSensorTargetCreatureIdTooltip = "最近一次被扫描到的生物体的 id。";

    std::string const NeuronInputTooltipByChannel[8] = {
        "以下细胞功能会将其输出写入通道 #0：\n\n" ICON_FA_CHEVRON_RIGHT " 神经元\n\n" ICON_FA_CHEVRON_RIGHT " 构造器：0（无法"
        "构造下一个细胞，例如能量不足、所需连接检查未通过、完整性检查未通过），1（下一个细胞构建"
        "成功）\n\n" ICON_FA_CHEVRON_RIGHT " 传感器：0（无匹配）或 1（有匹配）\n\n" ICON_FA_CHEVRON_RIGHT " 攻击器：与所获"
        "能量成正比的数值\n\n" ICON_FA_CHEVRON_RIGHT " 注入器：0（未找到细胞）或 1（注入进行中或已完成）\n\n" ICON_FA_CHEVRON_RIGHT
        " 重连器：0（未建立/断开连接）或 1（已建立/断开连接）",
        "以下细胞功能会将其输出写入通道 #1：\n\n" ICON_FA_CHEVRON_RIGHT " 神经元\n\n" ICON_FA_CHEVRON_RIGHT " 传感器：最近一次匹配的密度",
        "以下细胞功能会将其输出写入通道 #2：\n\n" ICON_FA_CHEVRON_RIGHT " 神经元\n\n" ICON_FA_CHEVRON_RIGHT " 传感器：最近一次匹配的距离（0 = 很远，1 = 很近）",
        "以下细胞功能会将其输出写入通道 #3：\n\n" ICON_FA_CHEVRON_RIGHT " 神经元\n\n" ICON_FA_CHEVRON_RIGHT " 传感器：最近一次匹配的角度",
        "以下细胞功能会将其输出写入通道 #4：\n\n" ICON_FA_CHEVRON_RIGHT " 神经元",
        "以下细胞功能会将其输出写入通道 #5：\n\n" ICON_FA_CHEVRON_RIGHT " 神经元",
        "以下细胞功能会将其输出写入通道 #6：\n\n" ICON_FA_CHEVRON_RIGHT " 神经元",
        "以下细胞功能会将其输出写入通道 #7：\n\n" ICON_FA_CHEVRON_RIGHT " 神经元\n\n" ICON_FA_CHEVRON_RIGHT " 攻击器：若某细胞正被另一个攻击器细胞攻击，则为 1"
    };

    std::string const NeuronOutputTooltipByChannel[8] = {
        "以下细胞功能从通道 #0 获取输入：\n\n" ICON_FA_CHEVRON_RIGHT " 神经元\n\n" ICON_FA_CHEVRON_RIGHT " 构造器：abs(value) > "
        "阈值 时激活构造器（仅在“手动”模式下需要）\n\n" ICON_FA_CHEVRON_RIGHT " 传感器：abs(value) > 阈值 时激活"
        "传感器\n\n" ICON_FA_CHEVRON_RIGHT " 攻击器：abs(value) > 阈值 时激活攻击器\n\n" ICON_FA_CHEVRON_RIGHT " 注入器：abs(value) > 阈值 时"
        "激活注入器\n\n" ICON_FA_CHEVRON_RIGHT " 肌肉：运动、弯曲或伸展/收缩的强度。负号表示"
        "相反的动作。\n\n" ICON_FA_CHEVRON_RIGHT " 重连器：value > 阈值 触发与附近细胞建立连接，value < -阈值 触发断开连接\n\n"
        ICON_FA_CHEVRON_RIGHT " 引爆器：abs(value) > 阈值 时激活引爆器",
        "以下细胞功能从通道 #1 获取输入：\n\n" ICON_FA_CHEVRON_RIGHT " 神经元\n\n" ICON_FA_CHEVRON_RIGHT " 肌肉：此通道"
        "仅用于弯曲产生的加速度。如果通道 #1 的符号与通道 #0 的符号不同，弯曲过程中将不会获得"
        "加速度。",
        "以下细胞功能从通道 #2 获取输入：\n\n" ICON_FA_CHEVRON_RIGHT " 神经元",
        "以下细胞功能从通道 #3 获取输入：\n\n" ICON_FA_CHEVRON_RIGHT " 神经元\n\n" ICON_FA_CHEVRON_RIGHT
        " 肌肉：此通道用于运动模式下的肌肉。它编码运动相对于传感器细胞先前"
        "检测到的目标（如果启用了参数“朝目标移动”）或相对于发出输入信号的相邻细胞方向"
        "（如果禁用了参数“朝目标移动”）的相对角度。-0.5 对应 -180 度，+0.5 对应 +180 度。",
        "以下细胞功能从通道 #4 获取输入：\n\n" ICON_FA_CHEVRON_RIGHT " 神经元",
        "以下细胞功能从通道 #5 获取输入：\n\n" ICON_FA_CHEVRON_RIGHT " 神经元",
        "以下细胞功能从通道 #6 获取输入：\n\n" ICON_FA_CHEVRON_RIGHT " 神经元",
        "以下细胞功能从通道 #7 获取输入：\n\n" ICON_FA_CHEVRON_RIGHT " 神经元"
    };

    std::string const CreatorPencilRadiusTooltip = "画笔的半径，以细胞数量为单位。";

    std::string const CreatorAscendingExecutionOrderNumberTooltip =
        "每个生成的细胞的“执行顺序编号”都比前一个生成的细胞大 1。";

    std::string const CreatorRectangleWidthTooltip = "矩形的宽度，以细胞为单位。";

    std::string const CreatorRectangleHeightTooltip = "矩形的高度，以细胞为单位。";

    std::string const CreatorHexagonLayersTooltip = "从中心起算的层数，以细胞为单位。";

    std::string const CreatorDiscOuterRadiusTooltip = "圆盘的外半径，以细胞为单位。";

    std::string const CreatorDiscInnerRadiusTooltip = "圆盘的内半径，以细胞为单位。";

    std::string const CreatorDistanceTooltip = "两个相连细胞之间的距离。";

    std::string const CreatorStickyTooltip = "如果选择了“粘性”属性，所创建的细胞通常可以形成进一步的连接。也就是说，它们在碰撞后可以"
                                             "与其他细胞网络“粘在一起”。";

    std::string const LoginHowToCreateNewUseTooltip = "请输入想要使用的用户名和密码，然后点击“创建用户”按钮继续。";

    std::string const LoginForgotYourPasswordTooltip = "请输入用户名，然后点击“重置密码”按钮继续。";

    std::string const LoginSecurityInformationTooltip =
        "到服务器的数据传输通过 https 加密。在服务器端，密码不以明文存储，而是作为加盐的 SHA-256 哈希"
        "值存储在数据库中。如果启用了“记住”开关，密码将存储在 Windows 注册表的路径 'HKEY_CURRENT_USER\\SOFTWARE\\alien' "
        "下；如果是其他操作系统，则存储在本地机器的 'settings.json' 中。";

    std::string const LoginRememberTooltip = "如果启用了“记住”开关，密码将存储在 Windows 注册表的路径 "
                                             "'HKEY_CURRENT_USER\\SOFTWARE\\alien' 下；如果是其他操作系统，则存储在本地机器的 'settings.json' 中。"
                                             "建议不要使用在其他地方也用到的密码。";

    std::string const LoginShareGpuInfoTooltip1 =
        "如果启用此选项，其他用户将能在浏览器窗口中看到你拥有以下显卡： ";
    std::string const LoginShareGpuInfoTooltip2 =
        "作为交换，你也将能够看到其他已分享显卡信息的注册用户的 GPU 信息。";

    std::vector<std::string> const ActivationFunctions = {"Sigmoid", "Binary step", "Identity", "Absolute value", "Gaussian"};

    std::string const BrowserWorkspaceTooltip =
        "有三个不同的工作区，你可以在其中查找并可能上传模拟和基因组：\n\n" ICON_FA_CHEVRON_RIGHT " alien-project：此"
        "工作区包含随发布版本一同提供的模拟。它们涵盖广泛，展示了不同的"
        "功能特性。\n\n" ICON_FA_CHEVRON_RIGHT " public：所有已登录用户都可以向公众分享他们的模拟和基因组。存储在此处的文件"
        "对所有用户可见。\n\n" ICON_FA_CHEVRON_RIGHT " private：每个用户帐户都有自己的私人空间。其中的模拟和基因组只对"
        "登录的用户可见。";

    std::string const ParameterRadiationAbsorptionLowGenomeComplexityPenaltyTooltip =
        "当增大此参数时，基因组复杂度较低的细胞从入射能量粒子中吸收的能量会更少。";
}
