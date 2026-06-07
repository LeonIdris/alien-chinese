#include "AboutDialog.h"

#include <imgui.h>

#include "Base/Resources.h"

#include "AlienImGui.h"
#include "StyleRepository.h"

AboutDialog::AboutDialog()
    : AlienDialog("关于")
{}

void AboutDialog::processIntern()
{
    ImGui::Text("人工生命环境（Artificial Life Environment），版本 %s\n\n是一个由 Christian Heinemann 发起并维护的开源项目。", Const::ProgramVersion.c_str());

    ImGui::Dummy({0, ImGui::GetContentRegionAvail().y - scale(50.0f)});
    AlienImGui::Separator();

    if (AlienImGui::Button("确定")) {
        close();
    }
    ImGui::SetItemDefaultFocus();
}
