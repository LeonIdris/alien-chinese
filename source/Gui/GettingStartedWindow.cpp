#include "GettingStartedWindow.h"

#include <imgui.h>
#include <Fonts/IconsFontAwesome5.h>

#include "StyleRepository.h"
#include "AlienImGui.h"

#ifdef _WIN32
#include <windows.h>
#endif

void GettingStartedWindow::initIntern()
{
    _showAfterStartup = _on;
}


GettingStartedWindow::GettingStartedWindow()
    : AlienWindow("入门指南", "windows.getting started", true)
{}

void GettingStartedWindow::shutdownIntern()
{
    _on = _showAfterStartup;
}

void GettingStartedWindow::processIntern()
{
    drawTitle();

    if (ImGui::BeginChild("##", ImVec2(0, ImGui::GetContentRegionAvail().y - scale(50.0f)), false)) {
        ImGui::PushTextWrapPos(ImGui::GetCursorPos().x + ImGui::GetContentRegionAvail().x);

        /**
         * INTRO
         */
        drawHeading1("简介");

        ImGui::Text("ALIEN 是一款人工生命与物理模拟工具，基于由 CUDA 驱动的二维粒子引擎，可模拟软体和流体。");
        ImGui::Text(
            "每个粒子都可以配备更高层级的功能，包括传感器、肌肉、神经元、构造器等等，从而"
            "模拟生物细胞或机器人组件的某些功能。多细胞有机体被模拟为粒子构成的网络，这些粒子通过它们之间的"
            "连接交换能量和信息。该引擎包含一套遗传系统，能够将有机体的"
            "蓝图编码到存储于各个细胞中的基因组里。模拟器能够模拟由不同种群栖居的"
            "完整生态系统，其中每个对象都由具有特定功能、相互作用的粒子组成（无论它模拟的是"
            "植物、食草动物、食肉动物、病毒、环境结构等等）。");

        /**
         * FIRST STEPS
         */
        drawHeading1("第一步");

        ImGui::Text("了解 ALIEN 模拟器最简单的方法是下载并运行一个现有的模拟文件。然后你可以尝试各种不同的"
                    "功能，并按自己的意愿修改模拟。");
        ImGui::Text(
            "在游戏内的模拟浏览器中可以找到各种各样的示例，展示了"
            "引擎的能力，从纯物理示例、自部署结构、自复制器到演化中的生态系统。如果尚未打开，请"
            "在菜单栏中调用“网络” " ICON_FA_LONG_ARROW_ALT_RIGHT " “浏览器”。"
            "模拟可以方便地从所连接的服务器（默认为 alien-project.org）下载或上传。"
            "若要将自己的模拟上传到服务器或为其他模拟评分，你需要注册一个新用户，这可以在"
            "登录对话框中完成。");

        ImGui::Text("不过一开始，你可以使用已经加载好的示例。最初建议先熟悉"
                    "时间控制和空间控制的窗口。操作应该相当直观，不需要更深入的知识。");
        drawItemText("在时间控制窗口中，可以启动或暂停模拟。必要时还可以调节"
                     "执行速度。此外，还可以计算并回退单个时间步，"
                     "以及为模拟创建快照，随时返回到该快照，而无需"
                     "从文件重新加载模拟。");
        drawItemText("空间控制窗口一方面整合了缩放信息和设置，另一方面提供了"
                     "缩放功能。在缩放/调整尺寸的对话框中，一个相当有用的功能是"
                     "“缩放内容”选项。如果启用，可以对原始世界进行"
                     "周期性的空间复制。");
        ImGui::Text("用户在显示模拟的视图中操作时，基本上有两种模式："
                    "导航模式和编辑模式。你可以通过点击屏幕左下角的编辑按钮，"
                    "或通过菜单中的“编辑器” " ICON_FA_LONG_ARROW_ALT_RIGHT " “激活”，在这两种模式之间切换。");
        drawItemText(
            "默认启用导航模式，它允许你连续地放大（按住鼠标左键）"
            "和缩小（按住鼠标右键）。或者，你也可以使用鼠标滚轮。按住鼠标中键"
            "并移动鼠标，可以平移所显示的世界区域。");
        drawItemText(
            "在编辑模式下，可以通过按住并移动鼠标右键，在运行中的模拟里推动物体。"
            "用鼠标左键则可以拖放对象。请试一试，这会非常有趣！编辑模式还允许你"
            "激活许多编辑窗口（图案编辑器、创建器、倍增器、基因组编辑器等等），其各种可能性可以随着时间逐步探索。"
            "几乎每个单独粒子的所有属性都可以被操控。此外，还提供了批量编辑功能。");

        ImGui::Text("为了能够对现有模拟进行实验，了解并修改"
                    "模拟参数非常重要。这可以在“模拟参数”窗口中完成。例如，"
                    "可以增大辐射强度，或调整摩擦力。各个参数的"
                    "说明可以在其旁边的提示中找到。");

        ImGui::Text(
            "ALIEN 通过一套包含 7 种不同颜色的颜色系统，让用户能够自定义基本实体。更确切地说，每个"
            "细胞都被分配一种特定颜色，从而可以根据细胞的颜色应用不同的模拟参数值。这"
            "使得可以为共存于同一世界的种群创建特定条件。例如，"
            "植物类有机体可能对辐射粒子有更高的吸收率，因而能够从中获取能量。");

        drawHeading2("重要提示");
        ImGui::Text(
            "在较旧的显卡上，或使用高分辨率（例如 4K）时，建议降低渲染的每秒帧数，"
            "因为这会显著提升模拟速度（每秒时间步数）。该调整可在显示设置中进行。");

        /**
         * EXAMPLES
         */
        drawHeading1("示例");
        drawParagraph(
            "ALIEN 附带了许多模拟文件，可以在浏览器窗口中找到。它们很适合用来试验程序的某些方面。"
            "我们挑选一些示例来做简要概览：");

        drawHeading2("流体、墙体与软体");
        drawParagraph("有几个纯物理模拟展示了引擎的能力。它们适合用来测试"
                      "诸如“平滑长度”“压力”“粘度”等模拟参数的影响。");
        drawItemText("Fluids/Pump with Soft-Bodies（流体/软体水泵）");
        drawItemText("Demos/Perpetual Motion Machine（演示/永动机）");
        drawItemText("Demos/Stormy Night（演示/暴风雨之夜）");

        drawHeading2("演化模拟");
        drawParagraph("通过为粒子网络附加更高层级的功能，可以构建复杂的多细胞有机体。由于它们会受到突变的影响，"
                      "因此可以随时间演化。以下示例既包含均质世界，也包含由自繁殖个体栖居的变化世界。不同的"
                      "选择压力控制着演化。");
        drawItemText("Deep Down Below/Selected Results（深渊之下/精选结果）");
        drawItemText("Primordial Ocean/Selected Results（原始海洋/精选结果）");
        drawItemText("v4.8-Evolution/Gradient/Selected Results（v4.8演化/梯度/精选结果）");
        drawItemText("Evolution Sandbox/Example（演化沙盒/示例）");
        drawItemText("Complex Evolution Testbed/Example（复杂演化试验台/示例）");

        drawHeading2("植物-食草动物生态系统");
        drawParagraph("通过根据颜色自定义细胞，可以指定不同类型的有机体。有许多示例"
                      "包含两个类别：植物和食草动物。植物能够消耗辐射粒子，而食草动物能够消耗植物。这种"
                      "简单的关系便已带来了有趣的动态变化，如以下示例所示。");
        drawItemText("Twin Worlds/Example（双子世界/示例）");
        drawItemText("Bugs and Flowers/Example（虫与花/示例）");
        drawItemText("Self-replicating Fluid/Initial Setting（自复制流体/初始设定）");

        drawHeading2("集群行为");
        drawParagraph("有强大的传感器可作为细胞功能使用，用于检测周围环境中特定颜色的聚集。"
                      "配备这些传感器的有机体能够感知其环境、滋养其神经网络并作出相应反应。");
        drawItemText("Swarms/Space Invaders（集群/太空侵略者）");
        drawItemText("Evolving Swarms/Example（演化集群/示例）");

        /**
         * BASIC NOTION
         */
        drawHeading1("基本概念");

        ImGui::Text("一般来说，在 ALIEN 模拟中，所有对象以及热辐射都由在"
                    "空旷空间中移动的不同类型粒子来建模。以下术语会经常用到：");

        ImGui::Spacing();
        drawHeading2("世界");
        ImGui::Text("ALIEN 世界是一个具有周期性边界条件的二维矩形区域。空间被建模为连续体。");

        ImGui::Spacing();
        drawHeading2("细胞");
        ImGui::Text(
            "细胞是构成一切的基本构件。它们可以彼此连接，也可以附着在背景上"
            "（用于模拟屏障），可以拥有特殊功能并传输信号。此外，细胞还具有各种物理属性，包括");
        drawItemText("在空间中的位置");
        drawItemText("速度");
        drawItemText("内部能量（可理解为其温度）");
        drawItemText("连接数上限");
        drawItemText("存活状态");

        ImGui::Spacing();
        drawHeading2("细胞连接");
        ImGui::Text(
            "细胞连接是两个细胞之间的键。它存储参考距离，以及两端各自相对于可能存在的另一条细胞"
            "连接的参考角度。参考距离和角度在连接建立时计算。一旦实际距离偏离了"
            "参考距离，两端便会产生拉力/推力。此外，当角度不匹配时，"
            "两端还会产生切向力。");

        ImGui::Spacing();
        drawHeading2("细胞功能");
        ImGui::Text("可以为细胞分配一种特殊功能，该功能会按固定时间间隔执行。目前已实现以下"
                    "功能：");
        drawItemText("神经元：它为细胞配备一个包含 8 个神经元的小型网络。它处理从相连细胞信号中获得的输入，并向其他相连细胞提供"
                     "输出信号。");
        drawItemText(
            "传输器：它将能量分配给其他构造器、传输器或周围的细胞。特别地，它可用于为活跃的"
            "构造器供能。触发它不需要信号。");
        drawItemText("构造器：构造器可以根据内置的基因组构建细胞网络。构建逐个细胞进行，并需要"
                     "能量。构造器既可以通过信号控制，也可以自动变为活跃（默认）。");
        drawItemText("注入器：它可以感染其他构造器细胞，以注入自己内置的基因组。");
        drawItemText("神经：一方面，它转发来自相连输入细胞的信号；另一方面，它可以选择性地"
                     "按特定间隔生成信号。");
        drawItemText("攻击器：它通过窃取能量来攻击来自其他细胞网络的周围细胞。");
        drawItemText("防御器：当附近另一个细胞发动攻击时，它会降低该攻击的强度。");
        drawItemText("肌肉：当肌肉细胞被激活时，它可以产生运动、弯曲，或改变细胞连接的长度。");
        drawItemText("传感器：如果被激活，它会进行远程扫描，探测特定颜色细胞的聚集。");
        drawItemText("重连器：能够动态地与其他指定颜色的细胞建立或断开连接。");
        drawItemText(
            "引爆器：一种可以由信号触发爆炸的细胞。它会为周围的对象产生大量动能。");

        ImGui::Spacing();
        drawHeading2("信号");
        drawParagraph(
            "细胞可以产生由 8 个值组成的信号，主要用于控制细胞功能，有时也被称为通道 #0 "
            "到通道 #7。这些状态会周期性刷新，具体是在细胞功能执行时刷新。更准确地说，每个细胞功能"
            "会按固定时间间隔执行（每 6 个时间步一次）。“执行顺序编号”指定了在这些间隔内的确切时间偏移。");
        drawParagraph("更新信号值的过程如下：首先，将所有输入信号（即"
                    "来自相连细胞、且其执行编号与输入执行编号相匹配的信号）的值求和。所得的和随后被用作"
                    "细胞功能的输入，细胞功能可能会改变这些值。接着，结果被用于生成输出信号。");

        ImGui::Spacing();
        drawHeading2("细胞颜色");
        drawParagraph("除了细胞功能之外，还可以使用颜色对细胞进行额外的用户自定义。为此，如有需要，大多数"
                    "模拟参数都可以针对每种颜色分别调整。因此，不同颜色的细胞可以拥有各自的"
                    "属性。");

        ImGui::Spacing();
        drawHeading2("细胞网络");
        drawParagraph("细胞网络是由细胞和细胞连接组成的连通图。因此，网络中的两个细胞要么直接相连，要么"
                    "通过其他细胞相连。细胞网络在物理上表现为一个特定的物体。");

        ImGui::Spacing();
        drawHeading2("基因组");
        drawParagraph("整个细胞网络的蓝图可以存储在基因组中。这些基因组由构造器细胞翻译成真实的细胞网络，"
              "并在必要时复制给它们的后代。此外，注入器细胞能够将自己的基因组注入到其他"
              "构造器细胞中，从而可以模拟病毒行为。");
        drawParagraph("ALIEN 中的一个基因组可以描述多个细胞网络，它们呈层次化结构，并可能在构建时彼此连接。更"
                      "确切地说，这意味着存在一个描述某个网络的顶层蓝图。如果该网络内还有更多的构造器细胞，"
                      "它们也可以包含更进一步的基因组，而这些基因组又描述其他细胞网络，依此类推。");

        ImGui::Spacing();
        drawHeading2("能量粒子");
        drawParagraph(
            "能量粒子是一种只具有能量值、位置和速度的粒子。与细胞不同，它们不能形成网络，也不能执行任何"
            "其他功能。能量粒子由细胞作为辐射或在衰变过程中产生，反过来也可以被吸收。");

        ImGui::Spacing();
        drawHeading2("图案");
        drawParagraph("图案是一组细胞网络和能量粒子的集合。");

        /**
         * SIMULATION PARAMETERS
         */
        drawHeading1("模拟参数");
        drawParagraph(
            "所有与模拟相关的参数都可以在此调整。默认情况下，参数对整个世界统一设置。然而，"
            "也可以让某些参数在特殊区域内局部变化。为此，你可以点击"
            "“+”按钮，在模拟参数窗口中创建一个新标签页。它会添加一个（边界模糊的）空间限定区域，在其中可以覆盖"
            "全局参数。该区域还会以"
            "不同的颜色显示。");
        drawParagraph("除此之外，许多参数还可以根据细胞颜色来设置。为此，请点击参数旁边的"
                      "“+”按钮。当你想要定义不同的物种类别时，这种自定义很有用。");
        drawParagraph("有时在滑块中很难设置精确的数值。这种情况下，你可以在按住 CTRL 键的同时点击滑块。这样"
                      "你就可以在输入框中输入确切的值，并按 ENTER 键确认。");
        drawParagraph("一般而言，可以设置以下几类参数。");
        drawHeading2("渲染");
        drawParagraph(
            "除了背景颜色之外，你还可以在此确定细胞的着色方式。每个细胞都被分配一种特定颜色，它既可用于"
            "自定义，默认情况下也用于渲染。然而，在演化模拟中，将突变体着以"
            "不同颜色会非常有用。这有助于更直观地评估多样性、突变率、成功的突变体等等。为此，你可以"
            "将细胞着色切换为突变 id。");
        drawHeading2("物理");
        drawParagraph("可以在这些设置中修改基本的物理属性。这包括调整辐射强度、各种阈值，以及"
                     "运动算法。这些改动可能会对性能产生重大影响，最坏情况下还可能导致程序崩溃。");
        drawHeading2("辐射源");
        drawParagraph("你可以选择性地通过打开相应的编辑器来定义辐射源。通常，所有细胞会随时间通过"
                      "发射粒子而损失能量。这些能量粒子在空间中穿行，并可在特定条件下被其他细胞吸收。当未"
                      "定义辐射源时，能量粒子会在细胞所在位置发射，随时间推移会在整个空间中形成大致均匀分布的"
                      "能量粒子。对于某些模拟，特别是在模拟植物物种时，指定明确的"
                      "辐射源（即能量粒子应在何处生成）会很有益处。这可以在“辐射源”窗口中实现。即使定义了辐射源，"
                      "细胞仍会损失与之前相同数量的能量。区别在于粒子现在会在"
                      "指定的源处生成。能量守恒原则依然保持不变。");
        drawHeading2("细胞专属参数");
        drawParagraph("当模拟由细胞网络组成的（自复制）个体，而不仅仅是纯"
                      "物理模拟时，这类参数尤为重要。许多不同的细胞功能都依赖于特定参数，可以在此调整。尤其"
                      "重要的是突变率和攻击功能的参数。借助后者，可以配置不同颜色"
                      "细胞之间的食物链。例如，在“食物链颜色矩阵”中，可以指定某种颜色的细胞只能"
                      "消耗另一种特定颜色的细胞，但不能消耗自身。");
        drawParagraph("突变率影响相应细胞修改其基因组的概率。调整这些速率时，应"
                      "注意不同类型的突变也会产生不同的影响。例如，“复制”突变对基因组的影响"
                      "比仅调整权重和偏置的“神经网络”突变要侵入性强得多。此外还应考虑到，对于"
                      "个体需要长时间自复制的演化模拟，应避免使用过高的突变率。"
                      "正确的取值最好通过实验来确定。");

        /**
         * EDITORS
         */
        drawHeading1("编辑器");
        drawParagraph(
            "如果你想设计自己的世界、场景或有机体，有许多不同的编辑器可供使用，其中一部分需要更深入的"
            "知识。要打开这些编辑器，你必须切换到编辑模式（例如点击左下角的图标）。下面给出各种"
            "可能性的简要概览。");
        drawHeading2("拖放");
        drawParagraph(
            "最简单的方式是用鼠标选择并移动对象。你可以在模拟视图中直接拖放细胞网络。这"
            "在运行中的模拟里也有效。当模拟暂停时，你可以按住鼠标右键选择一个要高亮的矩形区域。"
            "选区会以视觉方式高亮，并可通过拖放移动。在鼠标操作时按住 SHIFT 键，"
            "则只会移动选中的细胞，而不移动其所属的细胞网络。这可能导致未被选中的细胞连接被破坏或形成。");
        drawHeading2("创建器");
        drawParagraph("如果你想创建单个细胞、细胞网络或能量粒子，可以打开“创建器”窗口。在此窗口中，你还能"
                      "找到一种通过在模拟区域上徒手绘制来创建细胞结构的模式。所创建的细胞配有默认值，"
                      "如有需要可以稍后修改。");
        drawHeading2("图案编辑器");
        drawParagraph("已选中的细胞和能量粒子的物理属性，例如中心速度、位置、颜色等，可以"
                      "在“图案编辑器”中方便地更改。此外，选区还可以被保存、加载、复制和粘贴。");
        drawHeading2("基因组编辑器");
        drawParagraph("在“基因组编辑器”中，可以创建和修改描述细胞网络的基因组。每个标签页显示基因组的主体部分。"
                      "它是一个细胞序列，这些细胞应按该顺序被构建。如果其中某个细胞是构造器细胞，它会包含"
                      "一个额外的基因组，如有需要可以在单独的标签页中编辑。");
        drawParagraph("要将基因组翻译成实际结构，有两种选择：");
        drawItemText("你可以使用相应的工具栏按钮生成一个孢子。孢子是单个构造器细胞，它包含特定的基因组，"
                     "并拥有足够的能量来创建其中所描述的主结构。");
        drawItemText(
            "另一种选择是将基因组注入到现有的有机体中。为此，你必须选中该有机体，然后点击"
            "编辑器菜单中的“检查主基因组”。会打开一个窗口，显示该生物的现有基因组。然后你可以通过"
            "调用“从编辑器注入”按钮注入自己的基因组。");
        drawHeading2("对象检查");
        drawParagraph("几乎每个粒子的每项属性都可以查看和编辑。为此，可以将特殊的编辑窗口附加到"
                      "某个粒子上。要做到这一点，你必须选中一个或多个粒子（不要太多），然后从编辑器菜单调用“检查对象”。每个"
                      "选中的粒子现在都关联到一个窗口。甚至可以在运行中的模拟里查看这些编辑窗口。这样，"
                      "你就可以实时监控单个粒子的属性如何随时间变化。");
        drawHeading2("批量操作");
        drawParagraph("有各种批量编辑功能可供使用。一方面，图案编辑器允许更改整个选区的不同物理"
                      "属性。另一方面，可以通过“工具”菜单打开“批量操作”对话框。在此，可以全局修改细胞和"
                      "基因组的颜色、能量值以及其他属性。新值将从指定范围内随机选取。"
                      "同一细胞网络内的细胞将被赋予相同的值。");
        drawParagraph("此外，可以通过增大世界的尺寸，并用原始世界的副本填充由此产生的空白空间，来放大模拟。"
                      "如果你在“空间控制”窗口的调整尺寸对话框中设置一个新尺寸并"
                      "启用“缩放内容”，即可使用此功能。");
        /**
         * FREQUENTLY ASK QUESTIONS
         */
        drawHeading1("常见问题");

        drawHeading2("一个简单的自复制有机体是如何运作的？");
        drawParagraph("一般来说，ALIEN 中的有机体由一个细胞网络组成，其中的细胞通过信号相互"
                      "通信，协同工作。");
        drawParagraph(
            "一个简单的生物首先需要一个构造器细胞，它包含生物的基因组，并负责自复制。构造器细胞"
            "会被自动触发，并（一旦有足够能量）按照其基因组的描述逐个细胞地生成后代的"
            "细胞网络。后代的基因组也会被复制并放入后代的构造器细胞中。");
        drawParagraph(
            "自复制需要能量，而能量必须以某种方式获取。一方面，能量可以通过吸收四处飞行的"
            "能量粒子来获得。这可以成为植物类物种的主要能量来源。另一方面，也可以利用"
            "攻击器细胞。它们可以通过窃取能量来攻击其他有机体的细胞。如果攻击器细胞是该生物的一部分，它必须"
            "由信号显式触发。这个信号可能来自，例如，另一个配备了神经网络的细胞。攻击器细胞"
            "获得的能量会分配给附近的构造器或传输器细胞。");
        drawParagraph("要执行运动，有机体需要肌肉细胞。它们同样由信号控制。肌肉细胞可以在"
                      "多种模式下工作：弯曲、收缩/伸展，或产生一个冲量。");
        drawParagraph("为了感知环境，可以使用传感器细胞。当这种细胞被信号触发时，它会提供"
                      "关于特定颜色细胞聚集相对位置的信息，这些信息可以由例如"
                      "配备神经网络的细胞进一步处理。");

        drawHeading2("为什么辐射源不生成能量粒子？");
        drawParagraph("能量守恒原则在模拟中成立，这意味着能量粒子不能凭空"
                      "自发产生。这一原则对于确保长期模拟的稳定性起着至关重要的作用。如果定义了辐射"
                      "源，只有当某处某个细胞损失能量时，它才会发射一个粒子。反之，在没有辐射源的情况下，"
                      "任何发射出的能量粒子都会直接在相应细胞的空间附近产生。");
        drawParagraph("以细胞形式存在的物质，是辐射源发射粒子的前提。此外，模拟"
                      "参数应当被调整为能保证细胞随时间逐渐损失能量。");

        drawHeading2("如何引入神经网络？");
        drawParagraph("神经网络作为细胞功能提供。如果一个细胞被分配了“神经元”功能，它便拥有一个由 8 个"
                      "神经元组成的小型神经网络。然而，这些网络可以相互连接，形成任意大的网络，因为每个细胞会从"
                      "某些相连细胞的输出中接收输入。");
        drawParagraph("此外，这些网络可以由传感器供给输入，反过来也可以控制肌肉细胞和攻击器细胞。");

        drawHeading2("我应该运行模拟多久才能看到演化变化？");
        drawParagraph(
            "这取决于许多因素：模拟世界的大小、突变率、可由模拟参数影响的各种"
            "选择压力，以及自复制的时长。通常应等待数十代，这可能对应数十万乃至上百万个时间步。"
            "在拥有较小有机体和较高突变率的小世界中，视硬件情况，有时每分钟都能观察到演化变化。对于更复杂的"
            "模拟，则应预期需要几个小时。");

        drawHeading2("如何为模拟添加能量？");
        drawParagraph("为模拟添加能量可以增加可用资源，从而增加种群数量。有一种便捷的方式可以直接为"
                      "所有构造器细胞补充额外能量。这可以通过在模拟参数窗口中启用“外部能量控制”专家设置来实现。"
                      "接着，设置要添加的能量数量（例如，如果每个细胞有 100 个能量单位，1M 能量可维持 10K 个细胞）。"
                      "外部能量不会瞬间添加，而是按可在“流入”下指定的速率添加。");

        drawHeading2("首先，如何创建一个细胞信号？");
        drawParagraph("要激活大多数细胞功能，需要来自相连细胞的、以信号形式呈现的输入。生成信号最简单的"
                      "方法如下：");
        drawItemText("最直接的方法是使用一个按固定时间间隔生成信号的神经细胞。这样做的好处是"
            "你可以精确配置时间间隔的长度。");
        drawItemText("信号也可以在神经元细胞内通过偏置值生成。");
        drawParagraph("此外，其他细胞（例如构造器细胞）在被（自动）触发后也会提供输出信号。");

        //ImGui::Text("There is a lot to explore. ALIEN features an extensive graph and particle editor in order to build custom worlds with desired "
        //            "environmental structures and machines. A documentation with tutorial-like introductions to various topics can be found at");

        //ImGui::Dummy(ImVec2(0.0f, 20.0f));

        //ImGui::PushFont(StyleRepository::get().getMonospaceMediumFont());
        //auto windowWidth = ImGui::GetWindowSize().x;
        //auto weblink = "https://alien-project.gitbook.io/docs";
        //auto textWidth = ImGui::CalcTextSize(weblink).x;
        //ImGui::SetCursorPosX((windowWidth - textWidth) * 0.5f);
        //if(AlienImGui::Button(weblink)) {
        //    openWeblink(weblink);
        //}
        //ImGui::PopFont();

        ImGui::Dummy(ImVec2(0.0f, scale(20.0f)));

        ImGui::PopTextWrapPos();
    }
    ImGui::EndChild();

    AlienImGui::Separator();
    AlienImGui::ToggleButton(AlienImGui::ToggleButtonParameters().name("启动时显示"), _showAfterStartup);
}

void GettingStartedWindow::drawTitle()
{
    ImGui::PushStyleColor(ImGuiCol_Text, (ImU32)Const::HeadlineColor);

    ImGui::PushFont(StyleRepository::get().getMediumFont());
    ImGui::Text("What is ");
    ImGui::PopFont();

    ImGui::SameLine();
    AlienImGui::NegativeSpacing();
    ImGui::PushFont(StyleRepository::get().getMediumBoldFont());
    ImGui::Text("A");
    ImGui::PopFont();

    ImGui::SameLine();
    AlienImGui::NegativeSpacing();
    AlienImGui::NegativeSpacing();
    ImGui::PushFont(StyleRepository::get().getMediumFont());
    ImGui::Text("rtificial ");
    ImGui::PopFont();

    ImGui::SameLine();
    AlienImGui::NegativeSpacing();
    ImGui::PushFont(StyleRepository::get().getMediumBoldFont());
    ImGui::Text("LI");
    ImGui::PopFont();

    ImGui::SameLine();
    AlienImGui::NegativeSpacing();
    AlienImGui::NegativeSpacing();
    ImGui::PushFont(StyleRepository::get().getMediumFont());
    ImGui::Text("fe ");
    ImGui::PopFont();

    ImGui::SameLine();
    AlienImGui::NegativeSpacing();
    ImGui::PushFont(StyleRepository::get().getMediumBoldFont());
    ImGui::Text("EN");
    ImGui::PopFont();

    ImGui::SameLine();
    AlienImGui::NegativeSpacing();
    AlienImGui::NegativeSpacing();
    ImGui::PushFont(StyleRepository::get().getMediumFont());
    ImGui::Text("vironment ?");
    ImGui::PopFont();

    ImGui::PopStyleColor();
    AlienImGui::Separator();
}

void GettingStartedWindow::drawHeading1(std::string const& text)
{
    AlienImGui::Separator();
    ImGui::PushStyleColor(ImGuiCol_Text, (ImU32)Const::HeadlineColor);
    AlienImGui::BoldText(text);
    ImGui::PopStyleColor();
    AlienImGui::Separator();
}

void GettingStartedWindow::drawHeading2(std::string const& text)
{
    ImGui::Spacing();
    AlienImGui::BoldText(text);
}

void GettingStartedWindow::drawItemText(std::string const& text)
{
    ImGui::Text(ICON_FA_CHEVRON_RIGHT);
    ImGui::SameLine();
    AlienImGui::Text(text);
}

void GettingStartedWindow::drawParagraph(std::string const& text)
{
    AlienImGui::Text(text);
}
 